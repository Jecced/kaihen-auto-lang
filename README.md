# AutoLang

[简体中文](#简体中文) · [English](#english) · [日本語](#日本語) · [Languages](#languages)

## 简体中文

**AutoLang 是日版 Nintendo Switch 2 的 kaiHEN 语言插件。** 启动时自动将内部语言从日语切换到指定语言，供跟随系统语言的游戏使用。

从 AutoZH 升级时，先把旧的 `AutoZH.nso` 移出插件目录，避免两个插件同时运行。无需配置即可继续使用简体中文。

> [!IMPORTANT]
> 日版限定机重启后仍恢复日语。AutoLang 会在下次启动 kaiHEN 时重新检查语言。HOME 菜单仍显示日语。

### 工作方式

- 连续两次读到日语（`ja`）才尝试切换。其他语言保持不变。
- 每次启动最多写入一次。写入成功后等待约 250 毫秒，读回语言并记录结果，随后退出。
- 插件无需联网，不常驻后台，不修改区域、账号或游戏存档。

### 兼容性

AutoZH 0.1.0 曾在一台 **23.0.1** 日版限定机上验证简体中文。AutoLang 0.2.0 的多语言功能尚待实机验证。游戏须包含目标语言并跟随系统设置。

### 安装

需要已经能正常加载 NSO 插件的 kaiHEN。

1. 解压 `AutoLang-0.2.0.zip`。自行编译时使用 `build/AutoLang.nso` 和仓库根目录的 `AutoLang.ini`。
2. 完全关机再取卡。将 `AutoLang.nso` 复制到 SD 卡的 `/kaihen/plugins/`。需要自选语言时，将 `AutoLang.ini` 放在 `/kaihen/plugins/`，不要覆盖已有配置。
3. 照常启动 kaiHEN。等加载完成后再等几秒，关闭用于启动的游戏，重新打开支持目标语言的游戏。

只用默认简体中文时只需复制 `AutoLang.nso`。插件不会自动创建 `AutoLang.ini`。首次运行且写入成功后，同目录会出现 `AutoLang.log`。

```text
SD 卡根目录
└── kaihen/
    └── plugins/
        ├── AutoLang.nso
        ├── AutoLang.ini
        └── AutoLang.log
```

### 选择语言

编辑 `/kaihen/plugins/AutoLang.ini`，只保留一行设置，例如美式英语。配置在下次启动插件时读取。当前已是其他非日语语言时，修改配置不会强制覆盖。

```ini
language=en-US
```

可选值见[语言表](#languages)。文件使用 UTF-8，最大 1024 字节。允许空行、整行 `#` 或 `;` 注释和等号两侧的空格。键名和代码区分大小写。文件不存在时使用 `zh-Hans`。空文件、重复键、不支持的代码或读取失败都会跳过切换。当前加载方式仍需要 SD 卡。插件无法访问卡时，既不改语言，也无法更新日志。

### 停用

完全关机后，将 `AutoLang.nso` 删除。

### 如何判断切换是否成功

查看 SD 卡上的 `/kaihen/plugins/AutoLang.log`。下面是一次成功切换的示例。

```text
AutoLang 0.2.0
status=APPLIED
rc=0x00000000
config=ini
target=zh-Hans
before=ja
after=zh-Hans
writes=1
```

`writes` 是尝试写入的次数，每次启动最多一次。写入成功后，插件等待约 250 毫秒再读取语言。日志仅保留最近一次成功写入的记录。若日志不可写，插件仍会尝试切换，旧日志也可能保留。

| 状态 | 含义 |
| --- | --- |
| `APPLIED` | 已写入并读回目标语言 |
| `ALREADY` | 已经是目标语言，跳过写入 |
| `OTHER_LANGUAGE` | 初始语言为其他语言，保留原设置 |
| `CHANGED_EXTERNALLY` | 两次读取结果不同，跳过写入 |
| `READER_UNAVAILABLE`、`READ_FAILED`、`RECHECK_FAILED` | 无法取得读取服务或读取失败，未写入 |
| `WRITER_UNAVAILABLE`、`WRITE_FAILED` | 写入服务不可用或写入失败，查看 `rc` |
| `VERIFY_FAILED`、`MISMATCH` | 写入后无法确认结果或读回值不符，插件不会重试 |
| `CONFIG_INVALID` / `CONFIG_IO_ERROR` | 配置无效或无法读取，未写入语言 |
| `STARTED` | 只记录了开始，最终结果未知 |

AutoLang 的结果记录在 SD 卡上，不会追加到《文明 VII》的加载完成提示中。没有新日志时，先检查 `/kaihen/plugin-status.txt` 中 AutoLang 的加载状态。反馈问题时请附上主机系统版本、kaiHEN 版本、游戏名称和 AutoLang 相关的几行日志。请勿上传整张 SD 卡、账号资料或游戏存档。

### 从源码构建

在 Linux 或 WSL 中，安装 GNU Make 和支持 C11 的编译器后，执行 `make test` 即可运行模拟测试，无需 Switch 2 SDK。测试覆盖语言判断、服务不可用、写入失败、读回不一致及资源释放。

本版使用 Linux x86_64、devkitA64 GCC 15.2.0、elf2nso、libounce 20261127 和 libkaihen 20261128.1 构建。打包另需 Python 3 和 `liblz4.so.1`。参考 [ounce-devkit](https://github.com/ouncebrew/ounce-devkit) 和 [kaiHEN 插件接口](https://github.com/ouncebrew/kaihen/blob/20261128.1/libkaihen/PLUGINS.md)。

将 `DEVKITPRO` 指向含有 `devkitA64`、`tools`、`libounce` 和 `portlibs/switch2` 的安装目录，然后在仓库根目录执行以下命令。

```sh
make test
make package
```

仅编译时执行 `make`，产物为 `build/AutoLang.nso`。`make package` 还会运行测试，校验 ELF 与 NSO 程序段、符号和压缩包内容，生成 `dist/AutoLang-0.2.0.zip` 和对应的 SHA-256 校验文件。

### 许可与致谢

AutoLang 使用 [MIT 许可证](LICENSE)。感谢 kaiHEN、libounce 和 libnx 的贡献者。发行包中的 `LICENSES.txt` 保留这些依赖的许可声明。

---

## English

**AutoLang is a kaiHEN language plugin for the Japanese-language-only Nintendo Switch 2.** At startup it switches the internal setting from Japanese to your chosen language for games that follow the system setting.

If upgrading from AutoZH, move the old `AutoZH.nso` out of the plugins directory first to avoid running both plugins. Simplified Chinese remains the default.

> [!IMPORTANT]
> The Japanese-language-only model resets to Japanese after a reboot. AutoLang checks the language again the next time kaiHEN starts. The HOME Menu stays in Japanese.

### How it works

- AutoLang only attempts a change after reading Japanese (`ja`) twice in a row. It preserves all other languages.
- AutoLang makes at most one write attempt per launch. After a successful write, it waits about 250 ms, reads the setting back, logs the result, and exits.
- The plugin works offline, exits after each run, and leaves the region, accounts, and game saves untouched.

### Compatibility

AutoZH 0.1.0 was tested with Simplified Chinese on one Japanese-language-only console running **23.0.1**. AutoLang 0.2.0 still needs hardware testing. Games must include the target language and follow the system setting.

### Installation

You need a working kaiHEN setup that can load NSO plugins.

1. Extract `AutoLang-0.2.0.zip`. For a local build, use `build/AutoLang.nso` and the sample `AutoLang.ini` in the repository root.
2. Fully power off the console before removing the SD card. Copy `AutoLang.nso` into `/kaihen/plugins/`. To choose a language, place `AutoLang.ini` in `/kaihen/plugins/`. Keep any existing custom configuration.
3. Start kaiHEN as usual. Wait a few seconds after loading finishes, close the game you used to start it, and launch a game that supports your chosen language.

For Simplified Chinese, only `AutoLang.nso` is required. The plugin never creates `AutoLang.ini`. It creates `AutoLang.log` in the same folder on its first successful log write.

```text
SD card root
└── kaihen/
    └── plugins/
        ├── AutoLang.nso
        ├── AutoLang.ini
        └── AutoLang.log
```

### Choosing a language

Edit `/kaihen/plugins/AutoLang.ini` and keep one setting, for example US English. AutoLang reads it on its next launch. An existing non-Japanese setting takes precedence.

```ini
language=en-US
```

See the [language table](#languages). Use UTF-8 and at most 1024 bytes. Blank lines, whole-line comments starting with `#` or `;`, and spaces around `=` are allowed. Keys and codes are case-sensitive. A missing file defaults to `zh-Hans`. Empty files, duplicate keys, unsupported codes or read errors skip the change. The current loader still requires an SD card. If the card is inaccessible, the plugin skips the change and cannot update the log.

### Disabling AutoLang

Fully power off the console, then delete `AutoLang.nso`.

### Checking the result

Open `/kaihen/plugins/AutoLang.log` on the SD card. A successful switch looks like this.

```text
AutoLang 0.2.0
status=APPLIED
rc=0x00000000
config=ini
target=zh-Hans
before=ja
after=zh-Hans
writes=1
```

`writes` counts write attempts, with a maximum of one per launch. After a successful write, AutoLang waits about 250 ms before reading the setting back. The log holds only the most recent report it could save. If AutoLang cannot write the log, it still attempts the language change and an older report may remain on the card.

| Status | Meaning |
| --- | --- |
| `APPLIED` | The target language was written and verified. |
| `ALREADY` | The target language was already set. |
| `OTHER_LANGUAGE` | AutoLang detected another language and kept the original setting. |
| `CHANGED_EXTERNALLY` | The two readings differed, so AutoLang skipped the write. |
| `READER_UNAVAILABLE`, `READ_FAILED`, `RECHECK_FAILED` | The read service was unavailable or a read failed. AutoLang made no write attempt. |
| `WRITER_UNAVAILABLE`, `WRITE_FAILED` | The write service was unavailable or the write failed. Check `rc`. |
| `VERIFY_FAILED`, `MISMATCH` | AutoLang could not verify the write or read back a different value. It will not retry during this run. |
| `CONFIG_INVALID` / `CONFIG_IO_ERROR` | Invalid or unreadable configuration. No language write was attempted. |
| `STARTED` | Only the start of the run was recorded. The outcome is unknown. |

AutoLang saves the result on the SD card. It does not add a message to the loading confirmation in *Civilization VII*. If the log has not been updated, check the AutoLang entry in `/kaihen/plugin-status.txt` first. When reporting an issue, include the system version, kaiHEN version, game title, and only the relevant AutoLang log lines. Keep full SD card contents, account information, and game saves private.

### Building from source

On Linux or WSL, install GNU Make and a C11 compiler, then run `make test`. The simulated tests run without the Switch 2 SDK and cover language detection, unavailable services, failed writes, read-back mismatches, and resource cleanup.

This version was built on Linux x86_64 with devkitA64 GCC 15.2.0, elf2nso, libounce 20261127, and libkaihen 20261128.1. Packaging also requires Python 3 and `liblz4.so.1`. See [ounce-devkit](https://github.com/ouncebrew/ounce-devkit) and the [kaiHEN plugin interface](https://github.com/ouncebrew/kaihen/blob/20261128.1/libkaihen/PLUGINS.md).

Set `DEVKITPRO` to the installation directory containing `devkitA64`, `tools`, `libounce`, and `portlibs/switch2`. Run these commands from the repository root.

```sh
make test
make package
```

Run `make` to build just `build/AutoLang.nso`. The `make package` target also runs the tests, checks the ELF and NSO segments, symbols, and archive contents, then produces `dist/AutoLang-0.2.0.zip` and its SHA-256 checksum file.

### License and acknowledgments

AutoLang is available under the [MIT License](LICENSE). Thanks to the contributors to kaiHEN, libounce, and libnx. The release archive includes their license notices in `LICENSES.txt`.

---

## 日本語

**AutoLang は Nintendo Switch 2（日本語・国内専用）向けの kaiHEN 言語プラグインです。** 起動時に本体内部の言語設定を日本語から指定した言語に変更します。本体の言語設定に従うゲームで利用できます。

AutoZH から移行する場合は、同時に起動しないように旧版の `AutoZH.nso` をプラグインフォルダーの外に移してください。初期設定は従来どおり簡体字中国語です。

> [!IMPORTANT]
> 日本語・国内専用モデルでは、本体を再起動すると言語設定が日本語に戻ります。AutoLang は次に kaiHEN が起動したときに言語設定を再確認します。HOMEメニューの表示は日本語のままです。

### 仕組み

- 2 回続けて日本語（`ja`）と判定した場合だけ変更します。ほかの言語は変更しません。
- 書き込みは起動ごとに最大 1 回です。書き込みに成功すると、約 250 ミリ秒後に設定を読み直し、結果をログに記録して終了します。
- インターネット接続は不要です。バックグラウンドに常駐せず、地域設定、アカウント、ゲームのセーブデータも変更しません。

### 動作確認環境

旧版 AutoZH 0.1.0 では **23.0.1** の日本語・国内専用モデル 1 台で簡体字中国語への切り替えを確認しました。AutoLang 0.2.0 は実機未検証です。ゲーム側も指定言語と本体設定への追従に対応している必要があります。

### インストール

NSO プラグインを正常に読み込める kaiHEN 環境が必要です。

1. `AutoLang-0.2.0.zip` を展開します。自分でビルドした場合は `build/AutoLang.nso` とリポジトリ直下の `AutoLang.ini` を使います。
2. 本体の電源を完全に切ってから SD カードを取り出し、`AutoLang.nso` を `/kaihen/plugins/` にコピーします。言語を指定する場合は `AutoLang.ini` を `/kaihen/plugins/` に置きます。既存の設定は上書きしないでください。
3. いつもどおり kaiHEN を起動します。読み込みが完了して数秒待ち、起動に使ったゲームを終了して、指定言語に対応したゲームを起動し直します。

初期設定の簡体字中国語を使う場合は `AutoLang.nso` だけで動作します。`AutoLang.ini` は自動生成されません。初めてログの書き込みに成功すると、同じフォルダーに `AutoLang.log` が作成されます。

```text
SD カードのルート
└── kaihen/
    └── plugins/
        ├── AutoLang.nso
        ├── AutoLang.ini
        └── AutoLang.log
```

### 言語の選択

`/kaihen/plugins/AutoLang.ini` に設定を 1 行だけ記入します。次の例は米国英語です。次回の起動時に設定を読み込みます。すでに日本語以外の言語が設定されている場合は変更しません。

```ini
language=en-US
```

[言語一覧](#languages)から選択してください。UTF-8 で最大 1024 バイトです。空行、`#` または `;` で始まるコメント行、等号の前後の空白を使用できます。大文字と小文字は区別します。ファイルがない場合は `zh-Hans` を使います。空ファイル、キーの重複、未対応のコード、読み取りエラーの場合は変更を見送ります。現在の起動方法には SD カードが必要です。カードにアクセスできない場合、言語設定は変更されず、ログも更新されません。

### 無効にする方法

本体の電源を完全に切ってから、`AutoLang.nso` を削除します。

### 切り替え結果の確認

SD カードの `/kaihen/plugins/AutoLang.log` を開きます。切り替えに成功すると、次のように記録されます。

```text
AutoLang 0.2.0
status=APPLIED
rc=0x00000000
config=ini
target=zh-Hans
before=ja
after=zh-Hans
writes=1
```

`writes` は書き込みを試みた回数で、起動ごとに最大 1 回です。書き込みに成功すると、約 250 ミリ秒後に言語設定を読み直します。ログには最後に保存できた結果だけが残ります。ログを保存できない場合も言語の切り替えは試みますが、前回のログが残ることがあります。

| ステータス | 意味 |
| --- | --- |
| `APPLIED` | 指定言語への変更を読み取りで確認しました。 |
| `ALREADY` | すでに指定言語のため変更しませんでした。 |
| `OTHER_LANGUAGE` | ほかの言語が設定されていたため、元の設定を維持しました。 |
| `CHANGED_EXTERNALLY` | 2 回の読み取り結果が異なるため、書き込みを省略しました。 |
| `READER_UNAVAILABLE`、`READ_FAILED`、`RECHECK_FAILED` | 読み取りサービスを利用できないか、読み取りに失敗しました。書き込みは行っていません。 |
| `WRITER_UNAVAILABLE`、`WRITE_FAILED` | 書き込みサービスを利用できないか、書き込みに失敗しました。`rc` を確認してください。 |
| `VERIFY_FAILED`、`MISMATCH` | 書き込み後の確認に失敗したか、読み直した値が一致しませんでした。今回は再試行しません。 |
| `CONFIG_INVALID` / `CONFIG_IO_ERROR` | 設定が無効、または読み取れないため変更しませんでした。 |
| `STARTED` | 開始のみ記録されており、最終結果は不明です。 |

AutoLang は結果を SD カードに記録します。『シヴィライゼーション VII』の読み込み完了メッセージには追記されません。ログが更新されない場合は、まず `/kaihen/plugin-status.txt` で AutoLang の読み込み状況を確認してください。不具合を報告する際は、本体のシステムバージョン、kaiHEN のバージョン、ゲーム名、AutoLang に関係するログの数行を添えてください。SD カードの全内容やアカウント情報、ゲームのセーブデータは公開しないでください。

### ソースからのビルド

Linux または WSL に GNU Make と C11 対応のコンパイラーをインストールし、`make test` を実行します。模擬テストには Switch 2 SDK は不要です。言語の判定、サービスが利用できない場合の処理、書き込みの失敗、読み直した値の不一致、リソースの解放をテストします。

このバージョンは Linux x86_64 上で devkitA64 GCC 15.2.0、elf2nso、libounce 20261127、libkaihen 20261128.1 を使ってビルドしました。パッケージの作成には Python 3 と `liblz4.so.1` も必要です。[ounce-devkit](https://github.com/ouncebrew/ounce-devkit) と [kaiHEN のプラグイン仕様](https://github.com/ouncebrew/kaihen/blob/20261128.1/libkaihen/PLUGINS.md) を参照してください。

`DEVKITPRO` に `devkitA64`、`tools`、`libounce`、`portlibs/switch2` を含むインストール先のディレクトリを指定し、リポジトリのルートで次のコマンドを実行します。

```sh
make test
make package
```

ビルドのみを行う場合は `make` を実行します。出力先は `build/AutoLang.nso` です。`make package` はテストも実行し、ELF と NSO の各セグメント、シンボル、アーカイブの内容を検証してから、`dist/AutoLang-0.2.0.zip` と SHA-256 チェックサムファイルを生成します。

### ライセンスと謝辞

AutoLang は [MIT ライセンス](LICENSE) で配布しています。kaiHEN、libounce、libnx の開発に携わった皆様に感謝します。各ライブラリのライセンス表記は配布パッケージの `LICENSES.txt` に収録しています。

---

## Languages

| Code | 简体中文 | English | 日本語 |
| --- | --- | --- | --- |
| `zh-Hans` | 简体中文（默认） | Simplified Chinese (default) | 簡体字中国語（初期設定） |
| `zh-Hant` | 繁体中文 | Traditional Chinese | 繁体字中国語 |
| `en-US` | 美式英语 | US English | 英語（米国） |
| `ko` | 韩语 | Korean | 韓国語 |
| `en-GB` | 英式英语 | UK English | 英語（英国） |
| `fr` | 法语 | French | フランス語 |
| `de` | 德语 | German | ドイツ語 |
| `es` | 西班牙语 | Spanish | スペイン語 |
| `it` | 意大利语 | Italian | イタリア語 |
| `ru` | 俄语 | Russian | ロシア語 |
