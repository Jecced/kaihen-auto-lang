#ifndef AUTOZH_TEST
#include <switch.h>
#include <kaihen/plugin.h>
#endif
#include <stdio.h>
#include <string.h>

// 插件由 kaiHEN 初始化，不启动前台应用，也不使用图形或输入服务。
u32 __nx_applet_type = AppletType_None;
size_t __nx_heap_size = 0x200000;
void __appInit(void) {}
void __appExit(void) {}

static const char log_path[] = "/kaihen/AutoZH.log";
static const char target[8] = "zh-Hans";
static const char japanese[8] = "ja";

typedef struct {
    const char *status;
    Result rc;
    u64 before, after;
    unsigned writes;
} Report;

static u64 code(const char tag[8]) {
    u64 value;
    memcpy(&value, tag, sizeof(value));
    return value;
}

// 只写本插件自己的诊断文件，保留最近一次的结果。
static void save_report(FsFileSystem *sd, const Report *r) {
    if (!sd) return;
    char line[256];
    int len = snprintf(line, sizeof(line),
        "AutoZH 0.1.0\nstatus=%s\nrc=0x%08x\nbefore=%.8s\nafter=%.8s\nwrites=%u\n",
        r->status, (unsigned)r->rc, (const char *)&r->before,
        (const char *)&r->after, r->writes);
    if (len <= 0 || (size_t)len >= sizeof(line)) return;
    FsFile file;
    if (R_FAILED(fsFsOpenFile(sd, log_path, FsOpenMode_Write, &file))) {
        if (R_FAILED(fsFsCreateFile(sd, log_path, 0, 0))) return;
        if (R_FAILED(fsFsOpenFile(sd, log_path, FsOpenMode_Write, &file))) return;
    }
    if (R_SUCCEEDED(fsFileSetSize(&file, len)))
        (void)fsFileWrite(&file, 0, line, (size_t)len, FsWriteOption_Flush);
    fsFileClose(&file);
}

static void apply_language(Report *r) {
    r->status = "READ_FAILED";
    r->rc = setGetLanguageCode(&r->before);
    if (R_FAILED(r->rc)) return;
    if (r->before != code(japanese)) {
        r->status = r->before == code(target) ? "ALREADY" : "OTHER_LANGUAGE";
        r->after = r->before;
        return;
    }

    r->status = "WRITER_UNAVAILABLE";
    r->rc = setsysInitialize();
    if (R_FAILED(r->rc)) return;

    // 再读一次避免覆盖启动过程中其他应用刚设置的语言。
    r->rc = setGetLanguageCode(&r->after);
    if (R_FAILED(r->rc)) {
        r->status = "RECHECK_FAILED";
    } else if (r->after != r->before) {
        r->status = "CHANGED_EXTERNALLY";
    } else {
        r->after = 0;
        r->writes = 1;
        r->rc = setsysSetLanguageCode(code(target));
        if (R_FAILED(r->rc)) {
            r->status = "WRITE_FAILED";
        } else {
            // 写入成功后只读验证。结果不确定时也不重复写。
            svcSleepThread(250000000);
            r->rc = setGetLanguageCode(&r->after);
            if (R_FAILED(r->rc)) r->status = "VERIFY_FAILED";
            else r->status = r->after == code(target) ? "APPLIED" : "MISMATCH";
        }
    }
    setsysExit();
}

int main(void) {
    Handle ready;
    Result rc = pluginRuntimeInitialize(&ready);
    if (R_FAILED(rc)) return 1;
    // 先完成启动握手，读卡或设置服务失败不阻塞后续插件。
    if (R_FAILED(svcSignalEvent(ready))) {
        pluginRuntimeExit();
        return 2;
    }
    FsFileSystem fs;
    bool fs_ready = R_SUCCEEDED(fsInitialize());
    FsFileSystem *sd = fs_ready && R_SUCCEEDED(fsOpenSdCardFileSystem(&fs)) ? &fs : NULL;
    Report r = {.status = "STARTED"};
    save_report(sd, &r);
    r.rc = setInitialize();
    if (R_SUCCEEDED(r.rc)) {
        apply_language(&r);
        setExit();
    } else {
        r.status = "READER_UNAVAILABLE";
    }
    save_report(sd, &r);
    if (sd) fsFsClose(sd);
    if (fs_ready) fsExit();
    pluginRuntimeExit();
    return 0;
}
