"""核对 NSO 的三个压缩段与源 ELF 后，生成含插件和可选配置的 SD 卡目录和独立说明。"""

import ctypes
import hashlib
import json
import os
from pathlib import Path
import struct
import subprocess
import zipfile


def check(condition, message):
    if not condition:
        raise ValueError(message)


def verify(nso, elf):
    check(nso[:4] == b"NSO0", "无效 NSO")
    check(elf[:6] == b"\x7fELF\x02\x01" and struct.unpack_from("<HH", elf, 16) == (3, 183),
          "需要 AArch64 小端 ELF64 位置无关程序")
    phoff, = struct.unpack_from("<Q", elf, 32)
    stride, count = struct.unpack_from("<HH", elf, 54)
    headers = [struct.unpack_from("<IIQQQQQQ", elf, phoff + i * stride) for i in range(count)]
    segments = [h for h in headers if h[0] == 1]
    check([h[1] for h in segments] == [5, 4, 6], "程序段权限异常")
    flags, = struct.unpack_from("<I", nso, 12)
    check(flags & 0x3f == 0x3f, "需要压缩并带 SHA-256 的三个程序段")
    lz4 = ctypes.CDLL("liblz4.so.1").LZ4_decompress_safe
    lz4.argtypes = [ctypes.c_char_p, ctypes.c_void_p, ctypes.c_int, ctypes.c_int]
    lz4.restype = ctypes.c_int
    end = 0x100
    for i, (_, _, offset, va, _, size, memsize, _) in enumerate(segments):
        pos, dest, length, extra = struct.unpack_from("<4I", nso, 16 + 16 * i)
        packed, = struct.unpack_from("<I", nso, 96 + 4 * i)
        check((dest, length) == (va, size) and pos == end and pos + packed <= len(nso),
              "压缩段范围不符")
        if i == 2:
            check(extra == memsize - size, "BSS 长度不符")
        end = pos + packed
        out = ctypes.create_string_buffer(length)
        check(lz4(nso[pos:end], out, packed, length) == length, "解压失败")
        check(out.raw == elf[offset:offset+size], "NSO 与 ELF 不符")
        check(hashlib.sha256(out.raw).digest() == nso[160+32*i:192+32*i], "段校验失败")
    check(end == len(nso), "NSO 包含多余数据")


def main():
    sdk = Path(os.environ["DEVKITPRO"])
    elf = Path("build/AutoLang.elf")
    nso = Path("build/AutoLang.nso").read_bytes()
    image = elf.read_bytes()
    verify(nso, image)
    version = "0.2.1"
    plugin_dir = "/kaihen/plugins/AutoLang"
    check(f"AutoLang {version}\n".encode() in image, "插件与发行包版本不一致")
    for suffix in ("ini", "log"):
        check(f"{plugin_dir}/AutoLang.{suffix}\0".encode() in image, "插件路径不匹配")
    toolbox = Path("toolbox.json").read_bytes()
    check(len(toolbox) <= 1024, "toolbox.json 超过 1 KiB")
    options = json.loads(toolbox.decode("utf-8"))
    check(options == {"requires_reboot": False, "load_priority": 50}
          and options["requires_reboot"] is False and type(options["load_priority"]) is int,
          "toolbox.json 参数不正确")
    nm = sdk / "devkitA64/bin/aarch64-none-elf-nm"
    check(not subprocess.check_output([nm, "-u", elf]).strip(), "存在未解析符号")
    symbols = subprocess.check_output([nm, elf], encoding="utf-8").splitlines()
    setters = [s.split()[-1] for s in symbols if s.split()[-1].startswith("setsysSet")]
    check(setters == ["setsysSetLanguageCode"], "存在非预期系统设置写入函数")
    docs = [sdk / "portlibs/switch2/share/licenses/kaihen/kaihen-ISC.txt",
            sdk / "libounce/licenses/libounce-ISC.txt", sdk / "libounce/licenses/libnx-ISC.txt"]
    files = {f"SD{plugin_dir}/AutoLang.nso": nso,
             f"SD{plugin_dir}/toolbox.json": toolbox,
             f"SD{plugin_dir}/AutoLang.ini": Path("AutoLang.ini").read_bytes(),
             "README.md": Path("README.md").read_bytes(),
             "LICENSE": Path("LICENSE").read_bytes(),
             "LICENSES.txt": b"\n\n".join(p.read_bytes() for p in docs)}
    out = Path(f"dist/AutoLang-{version}.zip")
    out.parent.mkdir(exist_ok=True)
    with zipfile.ZipFile(out, "w") as archive:
        for name, data in files.items():
            info = zipfile.ZipInfo(name, (2026, 12, 30, 0, 0, 0))
            info.external_attr = 0o100644 << 16
            archive.writestr(info, data, compress_type=zipfile.ZIP_DEFLATED)
    with zipfile.ZipFile(out) as archive:
        check(archive.testzip() is None and all(archive.read(k) == v for k, v in files.items()),
              "压缩包回读失败")
    digest = hashlib.sha256(out.read_bytes()).hexdigest()
    checksum = out.with_suffix(".zip.sha256")
    checksum.write_bytes(f"{digest}  {out.name}\n".encode("utf-8"))
    print("NSO/ELF, SHA-256, ZIP OK")
    print(hashlib.sha256(nso).hexdigest(), " AutoLang.nso")
    print(digest, out)


if __name__ == "__main__":
    main()
