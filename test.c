// 在主机上替换 SDK 边界，执行插件实际的入口、决策、回读和清理逻辑。
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef uint64_t u64;
typedef int64_t s64;
typedef uint32_t u32, Result, Handle;
typedef struct { int mode; } FsFileSystem, FsFile;
enum { AppletType_None, FsOpenMode_Write, FsWriteOption_Flush, FsOpenMode_Read, FsReadOption_None };
#define R_VALUE(rc) ((rc) & 0x3fffff)
#define MAKERESULT(mod, desc) ((mod) | ((desc) << 9))
#define R_FAILED(rc) ((rc) != 0)
#define R_SUCCEEDED(rc) ((rc) == 0)
enum Fault { OK, INIT, SIGNAL, NO_SD, NO_READER, READ, NO_WRITER,
             RECHECK, OTHER_APP, WRITE, VERIFY, IGNORED, SD_OPEN, INI_OPEN, INI_SIZE, INI_READ, SHORT_READ, NO_LOG };
static struct {
    enum Fault fault;
    u64 language;
    int reads, writes, opened, ready;
    bool created;
    unsigned create_calls;
    const char *ini, *target;
    size_t size;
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
    if (sim.fault == SD_OPEN) return 7;
    ++sim.opened;
    return 0;
}
static void fsFsClose(FsFileSystem *s) { assert(s); --sim.opened; }
static Result fsFsOpenFile(FsFileSystem *s, const char *path, int mode, FsFile *f) {
    assert(s && f);
    f->mode = mode;
    if (mode == FsOpenMode_Read) {
        assert(!strcmp(path, "/kaihen/plugins/AutoLang/AutoLang.ini"));
        if (sim.fault == INI_OPEN) return 8;
        if (!sim.ini) return 0x202;
    } else {
        assert(mode == FsOpenMode_Write && !strcmp(path, "/kaihen/plugins/AutoLang/AutoLang.log"));
        if (!sim.created) return 0x202;
    }
    ++sim.opened;
    return 0;
}
static Result fsFileGetSize(FsFile *f, s64 *size) {
    assert(f->mode == FsOpenMode_Read);
    if (sim.fault == INI_SIZE) return 9;
    *size = (s64)sim.size;
    return 0;
}
static Result fsFileRead(FsFile *f, s64 off, void *buf, u64 n, u32 flags, u64 *got) {
    assert(f->mode == FsOpenMode_Read && !off && flags == FsReadOption_None);
    assert(n && n == sim.size && n <= 1024);
    if (sim.fault == INI_READ) return 10;
    *got = n - (sim.fault == SHORT_READ);
    memcpy(buf, sim.ini, *got);
    return 0;
}
static Result fsFsCreateFile(FsFileSystem *s, const char *path, int size, int flags) {
    assert(s && !strcmp(path, "/kaihen/plugins/AutoLang/AutoLang.log") && !size && !flags);
    ++sim.create_calls;
    if (sim.fault == NO_LOG) return 11;
    sim.created = true;
    return 0;
}
static Result fsFileSetSize(FsFile *f, int n) {
    assert(f->mode == FsOpenMode_Write && n > 0 && n < (int)sizeof(sim.log));
    sim.log[n] = 0;
    return 0;
}
static Result fsFileWrite(FsFile *f, int off, const void *buf, size_t n, int flags) {
    assert(f->mode == FsOpenMode_Write && !off && flags == FsWriteOption_Flush && n < sizeof(sim.log));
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
    u64 expected = 0;
    assert(sim.target && strlen(sim.target) < sizeof(expected));
    memcpy(&expected, sim.target, strlen(sim.target));
    assert(sim.ready && sim.reads == 2 && value == expected);
    assert(sim.language == 0x616a && sim.writes == 0);
    ++sim.writes;
    if (sim.fault == WRITE) return 6;
    if (sim.fault != IGNORED) sim.language = value;
    return 0;
}
static void svcSleepThread(int64_t ns) { assert(ns > 0 && ns < 1000000000); }

#define AUTOLANG_TEST
#define main plugin_main
#include "main.c"
#undef main

static void config_case(enum Fault fault, const char *ini, size_t size,
                         const char *target, const char *start, const char *expected) {
    memset(&sim, 0, sizeof(sim));
    sim.fault = fault;
    sim.ini = ini;
    sim.size = size;
    sim.target = target;
    memcpy(&sim.language, start, strlen(start));
    assert(plugin_main() == 0 && !sim.opened);
    if (!target) assert(!sim.reads && !sim.writes);
    assert(sim.writes == (int)(target && !strcmp(start, "ja")));
    if (fault == NO_LOG) {
        assert(!sim.log[0]);
        return;
    }
    char needle[100];
    snprintf(needle, sizeof(needle), "status=%s\n", expected);
    assert(strstr(sim.log, needle));
    if (target) {
        snprintf(needle, sizeof(needle), "config=ini\ntarget=%s\n", target);
        assert(strstr(sim.log, needle));
    }
}

// 模拟重新加载。每次启动有独立的资源计数，保留主机语言与卡上已有日志。
static void reload_case(const char *ini, const char *target, const char *expected,
                        int reads, int writes) {
    assert(sim.opened == 0 && sim.created);
    sim.ready = sim.reads = sim.writes = 0;
    sim.fault = OK;
    sim.ini = ini;
    sim.size = ini ? strlen(ini) : 0;
    sim.target = target;
    unsigned creates = sim.create_calls;
    assert(plugin_main() == 0 && sim.ready == 1 && sim.opened == 0);
    assert(sim.reads == reads && sim.writes == writes && sim.create_calls == creates);
    assert(strstr(sim.log, expected));
    assert(strstr(sim.log, "AutoLang 0.2.1\n"));
    char line[40];
    snprintf(line, sizeof(line), "target=%s\n", target ? target : "");
    assert(strstr(sim.log, line));
}

int main(void) {
    const struct { enum Fault fault; const char *start, *expected; int writes, exit; } cases[] = {
        {OK, "ja", "APPLIED", 1, 0}, {OK, "zh-Hans", "ALREADY", 0, 0},
        {OK, "zh-Hant", "OTHER_LANGUAGE", 0, 0}, {OK, "en-US", "OTHER_LANGUAGE", 0, 0},
        {INIT, "ja", NULL, 0, 1}, {SIGNAL, "ja", NULL, 0, 2},
        {NO_SD, "ja", NULL, 0, 0}, {SD_OPEN, "ja", NULL, 0, 0}, {NO_READER, "ja", "READER_UNAVAILABLE", 0, 0},
        {READ, "ja", "READ_FAILED", 0, 0}, {NO_WRITER, "ja", "WRITER_UNAVAILABLE", 0, 0},
        {RECHECK, "ja", "RECHECK_FAILED", 0, 0}, {OTHER_APP, "ja", "CHANGED_EXTERNALLY", 0, 0},
        {WRITE, "ja", "WRITE_FAILED", 1, 0}, {VERIFY, "ja", "VERIFY_FAILED", 1, 0},
        {IGNORED, "ja", "MISMATCH", 1, 0}
    };
    size_t count = sizeof(cases) / sizeof(*cases);
    for (size_t i = 0; i < count; ++i) {
        memset(&sim, 0, sizeof(sim));
        sim.fault = cases[i].fault;
        sim.target = "zh-Hans";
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
            assert(strstr(sim.log, "AutoLang 0.2.1\n"));
            assert(strstr(sim.log, "config=default\ntarget=zh-Hans\n"));
            fputs(sim.log, stdout);
        }
    }
    const char *tags[] = {"zh-Hans", "zh-Hant", "en-US", "ko", "en-GB",
                          "fr", "de", "es", "it", "ru"};
    for (size_t i = 0; i < sizeof(tags)/sizeof(tags[0]); ++i) {
        char ini[100];
        snprintf(ini, sizeof(ini), "\xef\xbb\xbf# test\r\n; xyz\r\n\n language \t= %s \r\n", tags[i]);
        config_case(OK, ini, strlen(ini), tags[i], "ja", "APPLIED");
        config_case(OK, ini, strlen(ini), tags[i], tags[i], "ALREADY");
        count += 2;
    }
    const char *invalid[] = {"", "# only", "language=", "lang=en-US", "language",
        "language=ja", "language=zh-Hantx", "language=en-us", "language=en-US\nlanguage=ko",
        "language=fr\nunknown=it", "language=en-US # bad", "language=en-US=ko", "[lang]\nlanguage=fr"};
    for (size_t i = 0; i < sizeof(invalid)/sizeof(invalid[0]); ++i) {
        config_case(OK, invalid[i], strlen(invalid[i]), NULL, "ja", "CONFIG_INVALID");
        ++count;
    }
    const char embedded[] = "language=en-US\0junk";
    config_case(OK, embedded, sizeof(embedded)-1, NULL, "ja", "CONFIG_INVALID");
    char large[MAX_CONFIG+1];
    memset(large, ' ', sizeof(large));
    memcpy(large, "language=fr", 11);
    config_case(OK, large, MAX_CONFIG, "fr", "ja", "APPLIED");
    config_case(OK, large, sizeof(large), NULL, "ja", "CONFIG_INVALID");
    count += 3;
    const char *ini = "language=en-US";
    for (enum Fault f = INI_OPEN; f <= SHORT_READ; ++f) {
        config_case(f, ini, strlen(ini), NULL, "ja", "CONFIG_IO_ERROR");
        ++count;
    }
    config_case(OK, ini, strlen(ini), "en-US", "zh-Hans", "OTHER_LANGUAGE");
    config_case(NO_LOG, ini, strlen(ini), "en-US", "ja", NULL);
    count += 2;
    FILE *sample = fopen("AutoLang.ini", "rb");
    assert(sample);
    size_t n = fread(large, 1, sizeof(large), sample);
    assert(feof(sample) && !ferror(sample));
    fclose(sample);
    config_case(OK, large, n, "zh-Hans", "ja", "APPLIED");
    ++count;
    // 只有旧日志、没有 INI 时，沿用简中且不新建任何文件。
    memset(&sim, 0, sizeof(sim));
    sim.target = "zh-Hans";
    sim.created = true;
    sim.language = 0x616a;
    assert(plugin_main() == 0 && !sim.opened && sim.create_calls == 0);
    assert(sim.writes == 1 && strstr(sim.log, "config=default\ntarget=zh-Hans\n"));
    ++count;
    // 上一轮已经从日语改为简中。修改配置也不能覆盖非日语设置。
    reload_case("language=zh-Hans", "zh-Hans", "status=ALREADY\n", 1, 0);
    reload_case("language=en-US", "en-US", "status=OTHER_LANGUAGE\n", 1, 0);
    assert(strstr(sim.log, "before=zh-Hans\nafter=zh-Hans\nwrites=0\n"));
    reload_case("language=", NULL, "status=CONFIG_INVALID\n", 0, 0);
    sim.language = code(japanese);
    reload_case("language=en-US", "en-US", "status=APPLIED\n", 3, 1);
    assert(strstr(sim.log, "before=ja\nafter=en-US\nwrites=1\n"));
    reload_case(NULL, "zh-Hans", "status=OTHER_LANGUAGE\n", 1, 0);
    assert(strstr(sim.log, "config=default\n") && strstr(sim.log, "after=en-US\nwrites=0\n"));
    count += 5;
    printf("%zu cases passed\n", count);
    return 0;
}
