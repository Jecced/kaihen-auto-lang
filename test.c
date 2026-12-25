// 在主机上替换 SDK 边界，执行插件实际的入口、决策、回读和清理逻辑。
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef uint64_t u64;
typedef uint32_t u32, Result, Handle;
typedef struct { int unused; } FsFileSystem, FsFile;
enum { AppletType_None, FsOpenMode_Write, FsWriteOption_Flush };
#define R_FAILED(rc) ((rc) != 0)
#define R_SUCCEEDED(rc) ((rc) == 0)
enum Fault { OK, INIT, SIGNAL, NO_SD, NO_READER, READ, NO_WRITER,
             RECHECK, OTHER_APP, WRITE, VERIFY, IGNORED };
static struct {
    enum Fault fault;
    u64 language;
    int reads, writes, opened, ready;
    bool created;
    char log[256];
} sim;

static Result pluginRuntimeInitialize(Handle *r) {
    if (sim.fault == INIT) return 1;
    ++sim.opened;
    *r = 3;
    return 0;
}
static Result svcSignalEvent(Handle r) {
    assert(r == 3);
    if (sim.fault == SIGNAL) return 2;
    sim.ready++;
    return 0;
}
static void pluginRuntimeExit(void) { --sim.opened; }
static Result fsInitialize(void) {
    assert(sim.ready == 1);
    if (sim.fault == NO_SD) return 1;
    ++sim.opened;
    return 0;
}
static void fsExit(void) { --sim.opened; }
static Result fsOpenSdCardFileSystem(FsFileSystem *s) {
    assert(s);
    ++sim.opened;
    return 0;
}
static void fsFsClose(FsFileSystem *s) { assert(s); --sim.opened; }
static Result fsFsOpenFile(FsFileSystem *s, const char *path, int mode, FsFile *f) {
    assert(s && f && mode == FsOpenMode_Write && !strcmp(path, "/kaihen/AutoZH.log"));
    if (!sim.created) return 1;
    ++sim.opened;
    return 0;
}
static Result fsFsCreateFile(FsFileSystem *s, const char *path, int size, int flags) {
    assert(s && !strcmp(path, "/kaihen/AutoZH.log") && !size && !flags);
    sim.created = true;
    return 0;
}
static Result fsFileSetSize(FsFile *f, int n) {
    assert(f && n > 0 && n < (int)sizeof(sim.log));
    sim.log[n] = 0;
    return 0;
}
static Result fsFileWrite(FsFile *f, int off, const void *buf, size_t n, int flags) {
    assert(f && !off && flags == FsWriteOption_Flush && n < sizeof(sim.log));
    memcpy(sim.log, buf, n);
    return 0;
}
static void fsFileClose(FsFile *f) { assert(f); --sim.opened; }
static Result setInitialize(void) {
    if (sim.fault == NO_READER) return 3;
    ++sim.opened;
    return 0;
}
static void setExit(void) { --sim.opened; }
static Result setsysInitialize(void) {
    if (sim.fault == NO_WRITER) return 4;
    ++sim.opened;
    return 0;
}
static void setsysExit(void) { --sim.opened; }
static Result setGetLanguageCode(u64 *out) {
    ++sim.reads;
    if ((sim.reads == 1 && sim.fault == READ) ||
        (sim.reads == 2 && sim.fault == RECHECK) ||
        (sim.reads == 3 && sim.fault == VERIFY)) return 5;
    if (sim.reads == 2 && sim.fault == OTHER_APP) memcpy(&sim.language, "en-US\0\0", 8);
    *out = sim.language;
    return 0;
}
static Result setsysSetLanguageCode(u64 value) {
    assert(sim.ready && sim.reads == 2 && !memcmp(&value, "zh-Hans", 8));
    assert(sim.language == 0x616a && sim.writes == 0);
    ++sim.writes;
    if (sim.fault == WRITE) return 6;
    if (sim.fault != IGNORED) sim.language = value;
    return 0;
}
static void svcSleepThread(int64_t ns) { assert(ns > 0 && ns < 1000000000); }

#define AUTOZH_TEST
#define main plugin_main
#include "main.c"
#undef main

int main(void) {
    const struct { enum Fault fault; const char *start, *expected; int writes, exit; } cases[] = {
        {OK, "ja", "APPLIED", 1, 0}, {OK, "zh-Hans", "ALREADY", 0, 0},
        {OK, "zh-Hant", "OTHER_LANGUAGE", 0, 0}, {OK, "en-US", "OTHER_LANGUAGE", 0, 0},
        {INIT, "ja", NULL, 0, 1}, {SIGNAL, "ja", NULL, 0, 2},
        {NO_SD, "ja", NULL, 1, 0}, {NO_READER, "ja", "READER_UNAVAILABLE", 0, 0},
        {READ, "ja", "READ_FAILED", 0, 0}, {NO_WRITER, "ja", "WRITER_UNAVAILABLE", 0, 0},
        {RECHECK, "ja", "RECHECK_FAILED", 0, 0}, {OTHER_APP, "ja", "CHANGED_EXTERNALLY", 0, 0},
        {WRITE, "ja", "WRITE_FAILED", 1, 0}, {VERIFY, "ja", "VERIFY_FAILED", 1, 0},
        {IGNORED, "ja", "MISMATCH", 1, 0}
    };
    size_t count = sizeof(cases) / sizeof(*cases);
    for (size_t i = 0; i < count; ++i) {
        memset(&sim, 0, sizeof(sim));
        sim.fault = cases[i].fault;
        memcpy(&sim.language, cases[i].start, strlen(cases[i].start));
        assert(plugin_main() == cases[i].exit);
        assert(sim.opened == 0 && sim.writes == cases[i].writes);
        if (cases[i].expected) {
            char needle[64];
            snprintf(needle, sizeof(needle), "status=%s\n", cases[i].expected);
            assert(strstr(sim.log, needle));
        } else assert(!sim.log[0]);
        if (i == 0) {
            assert(strstr(sim.log, "before=ja\nafter=zh-Hans\nwrites=1\n"));
            fputs(sim.log, stdout);
        }
    }
    printf("%zu cases passed\n", count);
    return 0;
}
