# AutoZH

[简体中文](#简体中文) · [English](#english) · [日本語](#日本語)

## 简体中文

**日版 Nintendo Switch 2 的 kaiHEN 简体中文插件。** 启动 kaiHEN 时，AutoZH 会自动把日语切换为简体中文，让跟随系统语言的游戏优先使用简体中文。

如果你平时用《文明 VII》读档启动 kaiHEN，装好插件后，**每次重启只需像往常一样读档一次**。等 kaiHEN 启动完成，等几秒会自动切换内部语言到简体中文（HOME界面不会切换）。

> [!IMPORTANT]
> 日版限定机重启后仍恢复日语。AutoZH 会在下次启动 kaiHEN 时重新检查语言。HOME 菜单仍显示日语。

### 工作方式

- 连续两次读到日语（`ja`）才尝试写入简体中文（`zh-Hans`）。如果已经是中文或其他语言，保留原设置。
- 每次启动最多写入一次。写入成功后等待约 250 毫秒，读回语言并记录结果，随后退出。
- 插件无需联网，不常驻后台，不修改区域、账号或游戏存档。

### 兼容性

AutoZH 0.1.0 已在一台系统版本为 **23.0.1** 的日版限定机上验证，实机日志确认语言从 `ja` 切换到 `zh-Hans`。其他机型和系统版本尚未验证。

### 安装

需要已经能正常加载 NSO 插件的 kaiHEN。

1. 从 [GitHub Releases](https://github.com/Jecced/kaihen-auto-zh/releases) 下载对应版本的 `AutoZH-*.zip`，解压后找到 `SD/kaihen/plugins/AutoZH.nso`。GitHub 自动生成的 `Source code` 压缩包不含编译好的插件。
2. 完全关机后取出 SD 卡，把 `AutoZH.nso` 放入卡上的 `/kaihen/plugins/`。只复制这个文件，保留其他插件。
3. 按原来的方式启动 kaiHEN。等加载完成后再等几秒，关闭用于启动的游戏，重新打开支持简体中文的游戏。

安装后的目录结构如下。

```text
SD 卡根目录
└── kaihen/
    └── plugins/
        └── AutoZH.nso
```

### 停用

完全关机后，将 `AutoZH.nso` 删除。

### 如何判断切换是否成功

查看 SD 卡上的 `/kaihen/AutoZH.log`。下面是一次成功切换的示例。

```text
AutoZH 0.1.0
status=APPLIED
rc=0x00000000
before=ja
after=zh-Hans
writes=1
```

`writes` 是尝试写入的次数，每次启动最多一次。写入成功后，插件等待约 250 毫秒再读取语言。日志仅保留最近一次成功写入的记录。若日志不可写，插件仍会尝试切换，旧日志也可能保留。

| 状态 | 含义 |
| --- | --- |
| `APPLIED` | 已写入并读回简体中文 |
| `ALREADY` | 已经是简体中文，跳过写入 |
| `OTHER_LANGUAGE` | 初始语言为其他语言，保留原设置 |
| `CHANGED_EXTERNALLY` | 两次读取结果不同，跳过写入 |
| `READER_UNAVAILABLE`、`READ_FAILED`、`RECHECK_FAILED` | 无法取得读取服务或读取失败，未写入 |
| `WRITER_UNAVAILABLE`、`WRITE_FAILED` | 写入服务不可用或写入失败，查看 `rc` |
| `VERIFY_FAILED`、`MISMATCH` | 写入后无法确认结果或读回值不符，插件不会重试 |
| `STARTED` | 只记录了开始，最终结果未知 |

AutoZH 的结果记录在 SD 卡上，不会追加到《文明 VII》的加载完成提示中。没有新日志时，先检查 `/kaihen/plugin-status.txt` 中 AutoZH 的加载状态。反馈问题时请附上主机系统版本、kaiHEN 版本、游戏名称和 AutoZH 相关的几行日志。请勿上传整张 SD 卡、账号资料或游戏存档。

### 从源码构建

在 Linux 或 WSL 中，安装 GNU Make 和支持 C11 的编译器后，执行 `make test` 即可运行模拟测试，无需 Switch 2 SDK。测试覆盖语言判断、服务不可用、写入失败、读回不一致及资源释放。

本版使用 Linux x86_64、devkitA64 GCC 15.2.0、elf2nso、libounce 20261127 和 libkaihen 20261128.1 构建。打包另需 Python 3 和 `liblz4.so.1`。参考 [ounce-devkit](https://github.com/ouncebrew/ounce-devkit) 和 [kaiHEN 插件接口](https://github.com/ouncebrew/kaihen/blob/20261128.1/libkaihen/PLUGINS.md)。

将 `DEVKITPRO` 指向含有 `devkitA64`、`tools`、`libounce` 和 `portlibs/switch2` 的安装目录，然后在仓库根目录执行以下命令。

```sh
make test
make package
```

仅编译时执行 `make`，产物为 `build/AutoZH.nso`。`make package` 还会运行测试，校验 ELF 与 NSO 程序段、符号和压缩包内容，生成 `dist/AutoZH-0.1.0.zip` 和对应的 SHA-256 校验文件。

### 许可与致谢

AutoZH 使用 [MIT 许可证](LICENSE)。感谢 kaiHEN、libounce 和 libnx 的贡献者。发行包中的 `LICENSES.txt` 保留这些依赖的许可声明。

---

## English

**AutoZH is a kaiHEN plugin for the Japanese-language-only Nintendo Switch 2.** When kaiHEN starts, AutoZH switches the internal language setting from Japanese to Simplified Chinese. Games that follow the system language can then use Simplified Chinese.

If you usually start kaiHEN by loading a save in *Civilization VII*, **load that save once after each reboot, just as you normally would**. Within a few seconds of kaiHEN starting, AutoZH changes the internal language setting. The HOME Menu stays in Japanese.

> [!IMPORTANT]
> The Japanese-language-only model resets to Japanese after a reboot. AutoZH checks the language again the next time kaiHEN starts. The HOME Menu stays in Japanese.

### How it works

- AutoZH attempts to set Simplified Chinese (`zh-Hans`) only if it reads Japanese (`ja`) twice in a row. It leaves Chinese and all other languages unchanged.
- AutoZH makes at most one write attempt per launch. After a successful write, it waits about 250 ms, reads the setting back, logs the result, and exits.
- The plugin works offline, exits after each run, and leaves the region, accounts, and game saves untouched.

### Compatibility

AutoZH 0.1.0 was tested on one Japanese-language-only console running system version **23.0.1**. The device log confirmed a change from `ja` to `zh-Hans`. Other models and system versions have yet to be tested.

### Installation

You need a working kaiHEN setup that can load NSO plugins.

1. Download the `AutoZH-*.zip` asset for your version from [GitHub Releases](https://github.com/Jecced/kaihen-auto-zh/releases). Extract it and locate `SD/kaihen/plugins/AutoZH.nso`. GitHub’s automatically generated `Source code` archives do not include the compiled plugin.
2. Fully power off the console before removing the SD card. Copy only `AutoZH.nso` to `/kaihen/plugins/` on the card. Leave the other plugins in place.
3. Start kaiHEN as usual. Wait a few seconds after it finishes loading, close the game you used to start it, then launch a game that supports Simplified Chinese.

Your SD card should now look like this.

```text
SD card root
└── kaihen/
    └── plugins/
        └── AutoZH.nso
```

### Disabling AutoZH

Fully power off the console, then delete `AutoZH.nso`.

### Checking the result

Open `/kaihen/AutoZH.log` on the SD card. A successful switch looks like this.

```text
AutoZH 0.1.0
status=APPLIED
rc=0x00000000
before=ja
after=zh-Hans
writes=1
```

`writes` counts write attempts, with a maximum of one per launch. After a successful write, AutoZH waits about 250 ms before reading the setting back. The log holds only the most recent report it could save. If AutoZH cannot write the log, it still attempts the language change and an older report may remain on the card.

| Status | Meaning |
| --- | --- |
| `APPLIED` | AutoZH wrote Simplified Chinese and confirmed it by reading the setting back. |
| `ALREADY` | The language was already Simplified Chinese. AutoZH skipped the write. |
| `OTHER_LANGUAGE` | AutoZH detected another language and kept the original setting. |
| `CHANGED_EXTERNALLY` | The two readings differed, so AutoZH skipped the write. |
| `READER_UNAVAILABLE`, `READ_FAILED`, `RECHECK_FAILED` | The read service was unavailable or a read failed. AutoZH made no write attempt. |
| `WRITER_UNAVAILABLE`, `WRITE_FAILED` | The write service was unavailable or the write failed. Check `rc`. |
| `VERIFY_FAILED`, `MISMATCH` | AutoZH could not verify the write or read back a different value. It will not retry during this run. |
| `STARTED` | Only the start of the run was recorded. The outcome is unknown. |

AutoZH saves the result on the SD card. It does not add a message to the loading confirmation in *Civilization VII*. If the log has not been updated, check the AutoZH entry in `/kaihen/plugin-status.txt` first. When reporting an issue, include the system version, kaiHEN version, game title, and only the relevant AutoZH log lines. Keep full SD card contents, account information, and game saves private.

### Building from source

On Linux or WSL, install GNU Make and a C11 compiler, then run `make test`. The simulated tests run without the Switch 2 SDK and cover language detection, unavailable services, failed writes, read-back mismatches, and resource cleanup.

This version was built on Linux x86_64 with devkitA64 GCC 15.2.0, elf2nso, libounce 20261127, and libkaihen 20261128.1. Packaging also requires Python 3 and `liblz4.so.1`. See [ounce-devkit](https://github.com/ouncebrew/ounce-devkit) and the [kaiHEN plugin interface](https://github.com/ouncebrew/kaihen/blob/20261128.1/libkaihen/PLUGINS.md).

Set `DEVKITPRO` to the installation directory containing `devkitA64`, `tools`, `libounce`, and `portlibs/switch2`. Run these commands from the repository root.

```sh
make test
make package
```

Run `make` to build just `build/AutoZH.nso`. The `make package` target also runs the tests, checks the ELF and NSO segments, symbols, and archive contents, then produces `dist/AutoZH-0.1.0.zip` and its SHA-256 checksum file.

### License and acknowledgments

AutoZH is available under the [MIT License](LICENSE). Thanks to the contributors to kaiHEN, libounce, and libnx. The release archive includes their license notices in `LICENSES.txt`.

---

## 日本語

**AutoZH は、Nintendo Switch 2（日本語・国内専用）向けの kaiHEN プラグインです。** kaiHEN の起動時に、本体内部の言語設定を日本語から簡体字中国語に自動で切り替えます。本体の言語設定に従うゲームで簡体字中国語を使えるようになります。

普段『シドマイヤーズ シヴィライゼーション VII』のセーブデータを読み込んで kaiHEN を起動している場合、導入後も**本体を再起動するたびに、いつもどおりセーブデータを一度読み込むだけ**です。kaiHEN の起動が完了して数秒後に、内部の言語設定が簡体字中国語に切り替わります。HOMEメニューの表示は日本語のままです。

> [!IMPORTANT]
> 日本語・国内専用モデルでは、本体を再起動すると言語設定が日本語に戻ります。AutoZH は次に kaiHEN が起動したときに言語設定を再確認します。HOMEメニューの表示は日本語のままです。

### 仕組み

- 言語設定を 2 回続けて読み取り、どちらも日本語（`ja`）だった場合にのみ、簡体字中国語（`zh-Hans`）への変更を試みます。すでに中国語やほかの言語に設定されている場合は変更しません。
- 書き込みは起動ごとに最大 1 回です。書き込みに成功すると、約 250 ミリ秒後に設定を読み直し、結果をログに記録して終了します。
- インターネット接続は不要です。バックグラウンドに常駐せず、地域設定、アカウント、ゲームのセーブデータも変更しません。

### 動作確認環境

AutoZH 0.1.0 は、システムバージョン **23.0.1** の日本語・国内専用モデル 1 台で動作を確認しました。実機のログで `ja` から `zh-Hans` への切り替えを確認しています。ほかのモデルやシステムバージョンでは未検証です。

### インストール

NSO プラグインを正常に読み込める kaiHEN 環境が必要です。

1. [GitHub Releases](https://github.com/Jecced/kaihen-auto-zh/releases) から対象バージョンの `AutoZH-*.zip` をダウンロードし、展開して `SD/kaihen/plugins/AutoZH.nso` を取り出します。GitHub が自動生成する `Source code` にはビルド済みのプラグインは含まれません。
2. 本体の電源を完全に切ってから SD カードを取り出し、カードの `/kaihen/plugins/` に `AutoZH.nso` だけをコピーします。ほかのプラグインはそのまま残してください。
3. いつもどおり kaiHEN を起動します。読み込みが完了してから数秒待ち、起動に使ったゲームを終了して、簡体字中国語に対応したゲームを起動し直します。

インストール後のフォルダー構成は以下のとおりです。

```text
SD カードのルート
└── kaihen/
    └── plugins/
        └── AutoZH.nso
```

### 無効にする方法

本体の電源を完全に切ってから、`AutoZH.nso` を削除します。

### 切り替え結果の確認

SD カードの `/kaihen/AutoZH.log` を開きます。切り替えに成功すると、次のように記録されます。

```text
AutoZH 0.1.0
status=APPLIED
rc=0x00000000
before=ja
after=zh-Hans
writes=1
```

`writes` は書き込みを試みた回数で、起動ごとに最大 1 回です。書き込みに成功すると、約 250 ミリ秒後に言語設定を読み直します。ログには最後に保存できた結果だけが残ります。ログを保存できない場合も言語の切り替えは試みますが、前回のログが残ることがあります。

| ステータス | 意味 |
| --- | --- |
| `APPLIED` | 簡体字中国語に変更し、設定を読み直して確認しました。 |
| `ALREADY` | すでに簡体字中国語のため、書き込みを省略しました。 |
| `OTHER_LANGUAGE` | ほかの言語が設定されていたため、元の設定を維持しました。 |
| `CHANGED_EXTERNALLY` | 2 回の読み取り結果が異なるため、書き込みを省略しました。 |
| `READER_UNAVAILABLE`、`READ_FAILED`、`RECHECK_FAILED` | 読み取りサービスを利用できないか、読み取りに失敗しました。書き込みは行っていません。 |
| `WRITER_UNAVAILABLE`、`WRITE_FAILED` | 書き込みサービスを利用できないか、書き込みに失敗しました。`rc` を確認してください。 |
| `VERIFY_FAILED`、`MISMATCH` | 書き込み後の確認に失敗したか、読み直した値が一致しませんでした。今回は再試行しません。 |
| `STARTED` | 開始のみ記録されており、最終結果は不明です。 |

AutoZH は結果を SD カードに記録します。『シヴィライゼーション VII』の読み込み完了メッセージには追記されません。ログが更新されない場合は、まず `/kaihen/plugin-status.txt` で AutoZH の読み込み状況を確認してください。不具合を報告する際は、本体のシステムバージョン、kaiHEN のバージョン、ゲーム名、AutoZH に関係するログの数行を添えてください。SD カードの全内容やアカウント情報、ゲームのセーブデータは公開しないでください。

### ソースからのビルド

Linux または WSL に GNU Make と C11 対応のコンパイラーをインストールし、`make test` を実行します。模擬テストには Switch 2 SDK は不要です。言語の判定、サービスが利用できない場合の処理、書き込みの失敗、読み直した値の不一致、リソースの解放をテストします。

このバージョンは Linux x86_64 上で devkitA64 GCC 15.2.0、elf2nso、libounce 20261127、libkaihen 20261128.1 を使ってビルドしました。パッケージの作成には Python 3 と `liblz4.so.1` も必要です。[ounce-devkit](https://github.com/ouncebrew/ounce-devkit) と [kaiHEN のプラグイン仕様](https://github.com/ouncebrew/kaihen/blob/20261128.1/libkaihen/PLUGINS.md) を参照してください。

`DEVKITPRO` に `devkitA64`、`tools`、`libounce`、`portlibs/switch2` を含むインストール先のディレクトリを指定し、リポジトリのルートで次のコマンドを実行します。

```sh
make test
make package
```

ビルドのみを行う場合は `make` を実行します。出力先は `build/AutoZH.nso` です。`make package` はテストも実行し、ELF と NSO の各セグメント、シンボル、アーカイブの内容を検証してから、`dist/AutoZH-0.1.0.zip` と SHA-256 チェックサムファイルを生成します。

### ライセンスと謝辞

AutoZH は [MIT ライセンス](LICENSE) で配布しています。kaiHEN、libounce、libnx の開発に携わった皆様に感謝します。各ライブラリのライセンス表記は配布パッケージの `LICENSES.txt` に収録しています。
