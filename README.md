# UNIXシェル実装・リモートアクセスシステム

> **注記**
>
> 本プロジェクトは、英語圏の大学の環境で開発したものです。コード内のコメントはもともと英語で記述されており、日本語への翻訳には機械翻訳を用いています。翻訳後の内容については、自身で確認・修正を行っています。

## 概要

C 言語で実装した POSIX 対応のシェル環境です。スタンドアロンのシェル（Part 1）と、クライアント・サーバー型のリモートシェル（Part 2）の 2 部構成になっています。プロセス管理、パイプ・リダイレクション、ソケット通信など、OS の基礎的な仕組みを扱っています。

## 使用技術

- C 言語
- POSIX API（`fork`、`termios`、`unistd.h` など）
- BSD ソケット
- GNU Make

## 必要な環境

- GCC
- GNU Make
- UNIX 系環境（Windows の場合は WSL）

> **注意:** Unix API を使用するため、ネイティブ Windows ではコンパイルできません。Windows 環境では WSL をご利用ください。

---

## Part 1: スタンドアロンシェル

組み込みコマンド（`cd`、`pwd`、`history`、`exit`、`prompt`）、パイプ、リダイレクション、ワイルドカード、ジョブ制御などを備えたシェルです。

### ビルド

```bash
cd Part1Code
make
```

### 実行

```bash
./main
```

コマンド履歴は作業ディレクトリの `shellCommandHistory.txt` に保存されます。

---

## Part 2: リモートシェル（クライアント / サーバー）

ネットワーク経由でシェルセッションを提供するクライアント・サーバー構成です。サーバーはポート **40320** で待ち受けます。

### ビルド

Part 1 のオブジェクトファイルを Part 2 が参照するため、以下の順序でビルドしてください。

```bash
cd Part1Code
make

cd ../Part2Code/CommonFunctionality
make

cd ../Server
make

cd ../Client
make
```

### サーバーの実行

```bash
cd Part2Code/Server
./server          # 自作シェルを使用（デフォルト）
./server bash     # ホストの bash を使用
```

### クライアントの実行

```bash
cd Part2Code/Client
./client                  # 127.0.0.1:40320 に接続
./client 192.168.1.100    # サーバー IP を指定
```

### ログイン情報（動作確認用）

| ユーザー名 | パスワード |
|---|---|
| `test` | `test` |
| `admin` | `pass` |

---

## 補足

- Part 1 エントリーポイント: `Part1Code/main.c`
- Part 2 サーバー: `Part2Code/Server/server.c`
- Part 2 クライアント: `Part2Code/Client/client.c`
