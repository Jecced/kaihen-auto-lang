# AutoLang

[GitHub Releases](https://github.com/Jecced/kaihen-auto-lang/releases)

[简体中文](#简体中文) · [English](#english) · [日本語](#日本語) · [Languages](#languages)

## 简体中文

**AutoLang 是日版 Nintendo Switch 2 的 kaiHEN 语言插件。** 启动时自动将内部语言从日语切换到指定语言，供跟随系统语言的游戏使用。

> [!IMPORTANT]
> 日版限定机重启后仍恢复日语。AutoLang 会在下次启动 kaiHEN 时重新检查语言。HOME 菜单仍显示日语。

### 工作原理

- 连续两次读到日语（`ja`）才尝试切换。其他语言保持不变。
- 每次启动最多写入一次。写入成功后等待约 250 毫秒，读回语言并记录结果，随后退出。

### 验证情况

AutoLang 0.2.1 已通过 65 个模拟测试，并在一台运行 **23.0.1** 和 **kaiHEN 1.0.0** 的日版限定机上完成以下验证。

- 从 hbmenu **手动启动**插件后，`AutoLang.log` 显示插件读取了 INI 配置，将日语（`ja`）切换为简体中文（`zh-Hans`）。写入一次，回读结果一致。
- 主机重启并再次启动 kaiHEN 后，`plugin-status.txt` 中新增了 `AutoLang: running`，确认插件已**自动加载**。`AutoLang.log` 没有时间戳，无法单独确认这次是否再次写入。

AutoLang 0.2.0 已在一台系统版本为 **23.0.1** 的日版限定机上，分别从日语切换到**简体中文（`zh-Hans`）**和**美式英语（`en-US`）**。

[语言表](#languages)中的其余 8 个选项尚未实机验证。

### 安装

以下说明适用于 kaiHEN 1.0.0。解压 `AutoLang-0.2.1.zip`，确认目录结构如下。

```text
SD/
└── kaihen/
    └── plugins/
        └── AutoLang/
            ├── AutoLang.nso
            ├── AutoLang.ini
            └── toolbox.json
```

将整个 `AutoLang` 文件夹复制到 SD 卡的 `/kaihen/plugins/`。运行时，插件会在自己的文件夹中写入 `AutoLang.log`，只保留最近一次的结果。

**从 0.2.0 升级时**，请先备份原来的 `AutoLang.ini`。如果 `/kaihen/plugins/AutoLang.nso` 仍然存在，请把它移出插件目录，以免 kaiHEN 将旧版移入新目录并覆盖新版。要保留原来的语言选择，请用备份的 INI 替换新目录里的同名文件。0.2.1 只读取新目录。

### 选择语言

发布包自带的 `/kaihen/plugins/AutoLang/AutoLang.ini` 默认使用简体中文，直接使用即可。

```ini
# zh-Hans | zh-Hant | en-US | ko | en-GB | fr | de | es | it | ru
language=zh-Hans
```

如需美式英语，将设置行改为 `language=en-US`。配置文件缺失时仍默认使用简体中文，不会自动创建文件。

插件每次启动或重新加载时都会读取配置。当前语言为日语时才会切换。例如，当前已经是简体中文时，即使改成美式英语并重新加载，也会保留简体中文。

可选值见[语言表](#languages)。文件使用 UTF-8，最大 1024 字节。允许空行、整行 `#` 或 `;` 注释和等号两侧的空格。键名和代码区分大小写。空文件、重复键、不支持的代码或读取失败都会跳过切换。当前加载方式仍需要 SD 卡。插件无法访问卡时，既不改语言，也无法更新日志。

### 停用

完全关机后，将 `AutoLang.nso` 删除。

### 从源码构建

在 Linux 或 WSL 中，安装 GNU Make 和支持 C11 的编译器后，执行 `make test` 即可运行模拟测试，无需 Switch 2 SDK。测试覆盖语言判断、服务不可用、写入失败、读回不一致及资源释放。

本版使用 Linux x86_64、devkitA64 GCC 15.2.0、elf2nso、libounce 20261127 和 libkaihen 1.0.0 构建。打包另需 Python 3 和 `liblz4.so.1`。参考 [ounce-devkit](https://github.com/ouncebrew/ounce-devkit) 和 [kaiHEN 插件接口](https://github.com/ouncebrew/kaihen/blob/1.0.0/libkaihen/PLUGINS.md)。

将 `DEVKITPRO` 指向含有 `devkitA64`、`tools`、`libounce` 和 `portlibs/switch2` 的安装目录，然后在仓库根目录执行以下命令。

```sh
make test
make package
```

仅编译时执行 `make`，产物为 `build/AutoLang.nso`。`make package` 还会运行测试，校验 ELF 与 NSO 程序段、符号和压缩包内容，生成 `dist/AutoLang-0.2.1.zip` 和对应的 SHA-256 校验文件。

### 许可与致谢

AutoLang 使用 [MIT 许可证](LICENSE)。感谢 kaiHEN、libounce 和 libnx 的贡献者。发行包中的 `LICENSES.txt` 保留这些依赖的许可声明。

---

## English

**AutoLang is a kaiHEN language plugin for the Japanese-language-only Nintendo Switch 2.** When kaiHEN starts, AutoLang automatically switches the console’s internal language setting from Japanese to your chosen language. Games that follow the system language use this setting.

> [!IMPORTANT]
> The console reverts to Japanese after a reboot. AutoLang checks the language again the next time kaiHEN starts. The HOME Menu stays in Japanese.

### How it works

- AutoLang tries to switch languages only after two consecutive checks return Japanese (`ja`). It leaves all other languages unchanged.
- AutoLang makes at most one write attempt per launch. After a successful write, it waits about 250 ms, reads the setting back, logs the result, and exits.

### Test coverage

AutoLang 0.2.1 passed 65 simulated tests. We also tested it on one Japanese-language-only Nintendo Switch 2 running system version **23.0.1** and **kaiHEN 1.0.0**.

- After a **manual launch** from hbmenu, `AutoLang.log` showed that the plugin read the INI file, switched from Japanese (`ja`) to Simplified Chinese (`zh-Hans`) with one write, and verified the result.
- When kaiHEN started again after a reboot, a new `AutoLang: running` entry in `plugin-status.txt` confirmed **automatic loading**. `AutoLang.log` has no timestamp, so we could not verify a second write on that run.

We tested AutoLang 0.2.0 on one Japanese-language-only Nintendo Switch 2 running system version **23.0.1**. In separate tests, it successfully switched from Japanese to **Simplified Chinese (`zh-Hans`)** and from Japanese to **US English (`en-US`)**.

The other eight options in the [language table](#languages) have yet to be tested on hardware.

### Installation

These instructions cover kaiHEN 1.0.0. Extract `AutoLang-0.2.1.zip` and check the folder layout below.

```text
SD/
└── kaihen/
    └── plugins/
        └── AutoLang/
            ├── AutoLang.nso
            ├── AutoLang.ini
            └── toolbox.json
```

Copy the entire `AutoLang` folder to `/kaihen/plugins/` on the SD card. AutoLang writes the latest result to `AutoLang.log` in its own folder each time it runs.

**Upgrading from 0.2.0?** Back up your existing `AutoLang.ini` first. If `/kaihen/plugins/AutoLang.nso` is still present, move it out of the plugins folder so kaiHEN cannot move it over the new version. To keep your language selection, replace the bundled INI in the new folder with your backup. Version 0.2.1 reads only the new folder.

### Choosing a language

The `/kaihen/plugins/AutoLang/AutoLang.ini` file included in the release defaults to Simplified Chinese. You can use it as is.

```ini
# zh-Hans | zh-Hant | en-US | ko | en-GB | fr | de | es | it | ru
language=zh-Hans
```

For US English, change the setting to `language=en-US`. If the file is missing, AutoLang defaults to Simplified Chinese without creating a file.

AutoLang reads the configuration each time it starts or reloads. It switches only from Japanese. For example, if the console is already set to Simplified Chinese, changing the setting to US English and reloading the plugin leaves Simplified Chinese in place.

See the [language table](#languages) for valid codes. Save the file in UTF-8 and keep it at or below 1024 bytes. Blank lines, full-line comments starting with `#` or `;`, and spaces around the equals sign are allowed. Keys and language codes are case-sensitive. AutoLang skips the switch if the file is empty, contains duplicate keys or an unsupported code, or cannot be read.

The current loading method requires an SD card. If AutoLang cannot access the card, it leaves the language unchanged and cannot update the log.

### Disabling AutoLang

Fully power off the console, then delete `AutoLang.nso`.

### Building from source

On Linux or WSL, install GNU Make and a C11 compiler, then run `make test`. The simulated tests run without the Switch 2 SDK and cover language detection, unavailable services, failed writes, read-back mismatches, and resource cleanup.

This version was built on Linux x86_64 with devkitA64 GCC 15.2.0, elf2nso, libounce 20261127, and libkaihen 1.0.0. Packaging also requires Python 3 and `liblz4.so.1`. See [ounce-devkit](https://github.com/ouncebrew/ounce-devkit) and the [kaiHEN plugin interface](https://github.com/ouncebrew/kaihen/blob/1.0.0/libkaihen/PLUGINS.md).

Set `DEVKITPRO` to the installation directory containing `devkitA64`, `tools`, `libounce`, and `portlibs/switch2`. Run these commands from the repository root.

```sh
make test
make package
```

To build `build/AutoLang.nso` without packaging it, run `make`. Running `make package` also runs the tests, verifies the ELF and NSO segments, symbols, and archive contents, and generates `dist/AutoLang-0.2.1.zip` and its SHA-256 checksum file.

### License and acknowledgments

AutoLang is available under the [MIT License](LICENSE). Thanks to the contributors to kaiHEN, libounce, and libnx. The release archive includes their license notices in `LICENSES.txt`.

---

## 日本語

**AutoLang は Nintendo Switch 2（日本語・国内専用）向けの kaiHEN 言語プラグインです。** kaiHEN の起動時に、本体内部の言語設定を日本語から指定した言語に自動で切り替えます。本体の言語設定に従うゲームで利用できます。

> [!IMPORTANT]
> 日本語・国内専用モデルでは、本体を再起動すると言語設定が日本語に戻ります。AutoLang は次に kaiHEN が起動したときに言語設定を再確認します。HOMEメニューの表示は日本語のままです。

### 仕組み

- 言語設定を 2 回連続で読み取り、どちらも日本語（`ja`）だった場合にのみ切り替えを試みます。日本語以外の設定はそのまま維持します。
- 書き込みは起動ごとに最大 1 回です。書き込みに成功すると、約 250 ミリ秒後に設定を読み直し、結果をログに記録して終了します。

### 動作確認状況

AutoLang 0.2.1 は 65 件の模擬テストに合格しました。システムバージョン **23.0.1**、**kaiHEN 1.0.0** の Nintendo Switch 2（日本語・国内専用）1 台で、以下の動作も確認しました。

- **手動起動**　hbmenu から起動すると、INI ファイルの設定に従い、日本語（`ja`）から簡体字中国語（`zh-Hans`）に切り替わりました。`AutoLang.log` で、書き込みが 1 回で済み、読み直した値が設定と一致したことを確認しました。
- **自動読み込み**　本体の再起動後に kaiHEN を再び起動すると、`plugin-status.txt` に `AutoLang: running` が追加され、プラグインの自動読み込みを確認できました。`AutoLang.log` には時刻が記録されないため、このとき再度書き込みが行われたかどうかは確認できませんでした。

システムバージョン **23.0.1** の Nintendo Switch 2（日本語・国内専用）1 台で、AutoLang 0.2.0 の動作を確認しました。日本語から **簡体字中国語（`zh-Hans`）** への切り替えと、日本語から **英語（米国、`en-US`）** への切り替えにそれぞれ成功しました。

[言語一覧](#languages)にある残りの 8 言語は、まだ実機での動作を確認していません。

### インストール

以下は kaiHEN 1.0.0 向けの手順です。`AutoLang-0.2.1.zip` を展開し、フォルダー構成を確認してください。

```text
SD/
└── kaihen/
    └── plugins/
        └── AutoLang/
            ├── AutoLang.nso
            ├── AutoLang.ini
            └── toolbox.json
```

`AutoLang` フォルダーごと SD カードの `/kaihen/plugins/` にコピーしてください。実行するたびに、同じフォルダーの `AutoLang.log` に直近の結果が記録されます。

**0.2.0 から更新する場合**は、先に既存の `AutoLang.ini` をバックアップしてください。`/kaihen/plugins/AutoLang.nso` が残っていると、kaiHEN がそのファイルを新しいフォルダーに移動して新版を上書きするため、あらかじめプラグインフォルダーの外に移してください。以前の言語設定を引き継ぐには、新しいフォルダーの INI ファイルをバックアップで置き換えてください。0.2.1 は新しいフォルダーだけを参照します。

### 言語の選択

配布パッケージに含まれる `/kaihen/plugins/AutoLang/AutoLang.ini` は、初期設定のままで簡体字中国語を使用できます。

```ini
# zh-Hans | zh-Hant | en-US | ko | en-GB | fr | de | es | it | ru
language=zh-Hans
```

英語（米国）を指定するには、設定行を `language=en-US` に変更してください。設定ファイルがない場合は、ファイルを作成せずに既定の簡体字中国語を使用します。

起動時と再読み込み時に設定を読み込みます。言語を切り替えるのは本体の設定が日本語の場合だけです。例えば、すでに簡体字中国語になっている場合、英語（米国）を指定してプラグインを再読み込みしても簡体字中国語のままです。

指定できる言語コードは[言語一覧](#languages)を参照してください。ファイルは UTF-8 で保存し、サイズは 1024 バイト以内にしてください。空行、`#` または `;` で始まるコメント行、等号の前後の空白を使用できます。キー名と言語コードは大文字と小文字を区別します。ファイルが空の場合、キーが重複している場合、未対応のコードが指定されている場合、またはファイルを読み込めない場合は、言語を切り替えません。

現在の読み込み方式では SD カードが必要です。カードにアクセスできない場合、AutoLang は言語設定を変更せず、ログも更新できません。

### 無効にする方法

本体の電源を完全に切ってから、`AutoLang.nso` を削除します。

### ソースからのビルド

Linux または WSL に GNU Make と C11 対応のコンパイラーをインストールし、`make test` を実行します。模擬テストには Switch 2 SDK は不要です。言語の判定、サービスが利用できない場合の処理、書き込みの失敗、読み直した値の不一致、リソースの解放をテストします。

このバージョンは Linux x86_64 上で devkitA64 GCC 15.2.0、elf2nso、libounce 20261127、libkaihen 1.0.0 を使ってビルドしました。パッケージの作成には Python 3 と `liblz4.so.1` も必要です。[ounce-devkit](https://github.com/ouncebrew/ounce-devkit) と [kaiHEN のプラグイン仕様](https://github.com/ouncebrew/kaihen/blob/1.0.0/libkaihen/PLUGINS.md) を参照してください。

`DEVKITPRO` に `devkitA64`、`tools`、`libounce`、`portlibs/switch2` を含むインストール先のディレクトリを指定し、リポジトリのルートで次のコマンドを実行します。

```sh
make test
make package
```

ビルドのみを行う場合は `make` を実行します。出力先は `build/AutoLang.nso` です。`make package` はテストも実行し、ELF と NSO の各セグメント、シンボル、アーカイブの内容を検証してから、`dist/AutoLang-0.2.1.zip` と SHA-256 チェックサムファイルを生成します。

### ライセンスと謝辞

AutoLang は [MIT ライセンス](LICENSE) で配布しています。kaiHEN、libounce、libnx の開発に携わった皆様に感謝します。各ライブラリのライセンス表記は配布パッケージの `LICENSES.txt` に収録しています。

---

## Languages

| Code | 简体中文 | English | 日本語 | Test coverage |
| --- | --- | --- | --- | --- |
| `zh-Hans` | 简体中文（默认） | Simplified Chinese (default) | 簡体字中国語（初期設定） | Hardware (0.2.0, 0.2.1) + simulation |
| `zh-Hant` | 繁体中文 | Traditional Chinese | 繁体字中国語 | Simulation only |
| `en-US` | 美式英语 | US English | 英語（米国） | Hardware (0.2.0) + simulation |
| `ko` | 韩语 | Korean | 韓国語 | Simulation only |
| `en-GB` | 英式英语 | UK English | 英語（英国） | Simulation only |
| `fr` | 法语 | French | フランス語 | Simulation only |
| `de` | 德语 | German | ドイツ語 | Simulation only |
| `es` | 西班牙语 | Spanish | スペイン語 | Simulation only |
| `it` | 意大利语 | Italian | イタリア語 | Simulation only |
| `ru` | 俄语 | Russian | ロシア語 | Simulation only |
