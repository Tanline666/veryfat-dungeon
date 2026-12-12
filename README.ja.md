Wii Fit Plus
=============

<!-- markdownlint-disable MD033 -->
[<img src="https://decomp.dev/Tanline666/veryfat-dungeon.svg?w=512&h=256" width="512" height="256" alt="A visual">](進捗)
<!-- markdownlint-enable MD033 -->

[English version](README.md)

Wii Fit Plusの作業中の逆コンパイルです。

このリポジトリは、ゲーム元の資産やアセンブリコードを含まれません。既存のゲームコピーは必要です。\

サポートされるバージョン

- `RFPE01`: Rev 0 (US Product) **デフォルト**
- `HFNJ01_RELEASE`: Wii Fitからだチェックチャンネル Rev 0 (JP Release)

Special thanks to Kiwi and everyone besides myself who works on the Wii Sports project: the source files and included libraries are adapted from their work. Thank you!

Dependencies
============

Windows
--------

Windowsのユーザーは、ネイティブツーリングを使うのが**強いお勧めです。** WSLやmsys2の必要がありません。\
※WSLに実行すれば、[objdiff](#diffing)は自動的のリビルドのためのファイルシステムからの通知を受けません。

- [Python](https://www.python.org/downloads/)をインストールして、`%PATH%`に追加。
  - [Windows Store](https://apps.microsoft.com/store/detail/python-311/9NRWMJP3717K) の配信も可用です。
- [ninja](https://github.com/ninja-build/ninja/releases)をインストールして、`%PATH%`に追加。
  - pipでのquick installは `pip install ninja`

macOS
------

- [ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages)のインストール

  ```sh
  brew install ninja
  ```

32ビットバイナリのWindows実行ファイルをミニマルでwrapする[wibo](https://github.com/decompals/wibo)は自動的にダウンロードします。

Linux
------

- [ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages)のインストール

32ビットバイナリのWindows実行ファイルをミニマルでwrapする[wibo](https://github.com/decompals/wibo)は自動的にダウンロードします。

ビルド
========

- リポジトリをcloneして：

  ```sh
  git clone https://github.com/my/repo.git
  ```

- ゲームのディスクイメージを`orig/GAMEID`にコピーします。
  - サポートされるフォーマット： ISO (GCM)、RVZ、WIA、WBFS、CISO、NFS、GCZ、TGC
  - 初ビルドの後に、ディスクイメージを削除するのはOK。

- Configure:

  ```sh
  python configure.py
  ```

  `RFPE01`以外のバージョンを使いたいなら、そのバージョンを`--version`で指定して。

- Build:

  ```sh
  ninja
  ```

Diffing
=======

初ビルドが成功する後、`objdiff.json`がプロジェクトのルートに存在してるはずです。

最新の[encounter/objdiff](https://github.com/encounter/objdiff)リリースをダウンロードして、`File > Project... > Project directory`を設定してください。Configurationは自動的にロードするはずです。

左辺のオブジェクトを選択し、diffが始めます。プロジェクトへの変更（ソース、ヘッダー、`configure.py`、`splits.txt`および`symbols.txt`）は自動的のリビルドを飛ばします。

![](assets/objdiff.png)
