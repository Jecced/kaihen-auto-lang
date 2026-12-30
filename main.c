#ifndef AUTOLANG_TEST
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

#define AUTOLANG_DIR "/kaihen/plugins/AutoLang/"
static const char log_path[] = AUTOLANG_DIR "AutoLang.log";
static const char config_path[] = AUTOLANG_DIR "AutoLang.ini";
static const char languages[][8] = {
    "zh-Hans", "zh-Hant", "en-US", "ko", "en-GB", "fr", "de", "es", "it", "ru"
};
enum { MAX_CONFIG = 1024 };
static const char japanese[8] = "ja";

typedef struct {
    const char *status, *config, *target;
    Result rc;
    u64 before, after;
    unsigned writes;
} Report;

static u64 code(const char tag[8]) {
    u64 value;
    memcpy(&value, tag, sizeof(value));
    return value;
}

static char *trim(char *s) {
    s += strspn(s, " \t\r");
    size_t n = strlen(s);
    while (n && (s[n-1] == ' ' || s[n-1] == '\t' || s[n-1] == '\r')) --n;
    s[n] = 0;
    return s;
}

// 只接受一个 language 键。始终返回固定长度、补零的语言代码，避免读入任意值。
static const char *parse_config(char *text, size_t size) {
    if (memchr(text, 0, size)) return NULL;
    text[size] = 0;
    if (size >= 3 && !memcmp(text, "\xef\xbb\xbf", 3)) text += 3;
    const char *selected = NULL;
    while (*text) {
        char *line = text;
        text += strcspn(text, "\n");
        if (*text) *text++ = 0;
        line = trim(line);
        if (!*line || *line == '#' || *line == ';') continue;
        char *eq = strchr(line, '=');
        if (!eq || selected) return NULL;
        *eq++ = 0;
        if (strcmp(trim(line), "language")) return NULL;
        char *value = trim(eq);
        for (size_t i = 0; i < sizeof(languages)/sizeof(languages[0]); ++i) {
            if (strcmp(value, languages[i]) == 0) {
                selected = languages[i];
                break;
            }
        }
        if (!selected) return NULL;
    }
    return selected;
}

static bool load_config(FsFileSystem *sd, Report *r) {
    FsFile file;
    r->status = "CONFIG_IO_ERROR";
    r->config = "unreadable";
    r->rc = fsFsOpenFile(sd, config_path, FsOpenMode_Read, &file);
    // 仅文件不存在（FS PathNotFound）时沿用旧版默认语言。
    if (R_VALUE(r->rc) == MAKERESULT(2, 1)) {
        r->rc = 0;
        r->config = "default";
        r->target = languages[0];
        return true;
    }
    if (R_FAILED(r->rc)) return false;

    char text[MAX_CONFIG + 1];
    s64 size = 0;
    u64 got = 0;
    r->rc = fsFileGetSize(&file, &size);
    bool valid_size = size > 0 && size <= MAX_CONFIG;
    if (R_SUCCEEDED(r->rc) && valid_size)
        r->rc = fsFileRead(&file, 0, text, (u64)size, FsReadOption_None, &got);
    fsFileClose(&file);
    if (R_FAILED(r->rc) || (valid_size && got != (u64)size)) return false;
    r->config = "ini";
    if (valid_size) r->target = parse_config(text, (size_t)size);
    if (!r->target) {
        r->status = "CONFIG_INVALID";
        return false;
    }
    return true;
}

// 只写本插件自己的诊断文件，保留最近一次的结果。
static void save_report(FsFileSystem *sd, const Report *r) {
    if (!sd) return;
    char line[256];
    int len = snprintf(line, sizeof(line),
        "AutoLang 0.2.1\nstatus=%s\nrc=0x%08x\nconfig=%s\ntarget=%s\nbefore=%.8s\nafter=%.8s\nwrites=%u\n",
        r->status, (unsigned)r->rc, r->config, r->target ? r->target : "",
        (const char *)&r->before,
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
        r->status = r->before == code(r->target) ? "ALREADY" : "OTHER_LANGUAGE";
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
        r->rc = setsysSetLanguageCode(code(r->target));
        if (R_FAILED(r->rc)) {
            r->status = "WRITE_FAILED";
        } else {
            // 写入成功后只读验证。结果不确定时也不重复写。
            svcSleepThread(250000000);
            r->rc = setGetLanguageCode(&r->after);
            if (R_FAILED(r->rc)) r->status = "VERIFY_FAILED";
            else r->status = r->after == code(r->target) ? "APPLIED" : "MISMATCH";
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
    if (sd) {
        Report r = {.status = "STARTED", .config = "pending"};
        save_report(sd, &r);
        if (load_config(sd, &r)) {
            r.rc = setInitialize();
            if (R_SUCCEEDED(r.rc)) {
                apply_language(&r);
                setExit();
            } else {
                r.status = "READER_UNAVAILABLE";
            }
        }
        save_report(sd, &r);
        fsFsClose(sd);
    }
    if (fs_ready) fsExit();
    pluginRuntimeExit();
    return 0;
}
