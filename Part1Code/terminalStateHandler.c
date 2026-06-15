/*
terminalStateHandler.c
目的: 端末属性（raw モード）の保存・復元の実装
作成者: パスコー・セオ・ジェームズ
*/

#include <termios.h> // termios 構造体用
#include <unistd.h> // STD_FILENO 用
#include <sys/types.h> // pid_t 用
#include <stdlib.h> // atexit() 用
#include <stdio.h> // stderr 用
#include "terminalStateHandler.h"

/*
static変数を避ける方法を検討したが、atexit() の制約や
exit 組み込みコマンド経由で端末状態を引き回したくないことなどの要因から、
この方法が選ばれた。

static はテストや fork 後の挙動で問題になりやすいが、
これらの static変数が本プログラムのマルチプロセス処理やテストへの影響は非常に限定的なため、
他の方法の制約を踏まえてこの使用が許容された。

この状況の詳細はドキュメントに記載されている。
*/
static struct termios originalTerminalState; // 変更前の元の端末状態。状態復元に使用する
static int originalTerminalStateSaved = 0; // 元の端末状態が以前に 1 度設定されたかどうか

/*
目的:
    シェル起動時に元の端末状態を保存する。すべてのプロセスを通じて 1 度だけ呼び出せる。
    これは originalTerminalState への元の端末状態の割り当て/保存を担当するためである。
    raw モード中に再度呼び出されると、元の状態が raw/変更済みの現在の状態に設定され失われる。
    saveOriginalTerminalStateOnce は enableRawMode から 1 回だけ呼ぶ。
*/
void saveOriginalTerminalStateOnce()
{
    if (originalTerminalStateSaved) // 以前に 1 度保存済みなら元の状態を上書きしない
    {
        return;
    }

    // 現在の端末設定を originalTerminalState に保存する
    // 端末状態を取得できなかった場合はエラーを記録して終了する
    if (tcgetattr(STDIN_FILENO, &originalTerminalState) == -1)
    {
        fprintf(stderr, "Failed to save original terminal state\n");
        exit(1);
    }

    originalTerminalStateSaved = 1; // 元の状態が上書きされないようにする
}

/*
目的:
    端末を raw モード（キャノンモード・エコー無効）に設定する。
*/
void initializeRawMode()
{
    // 元の端末状態をベースに raw モードを形成する
    struct termios rawMode = originalTerminalState; // raw 動作モードの端末状態

    rawMode.c_lflag &= ~(ICANON | ECHO); // 行バッファリングと自動エコーを無効化する
    
    // VMIN を 1 に設定すると 1 文字入力されると読み取りが返る。
    // VTIME を 0 に設定すると 1 文字が利用可能になるまで読み取りがブロックする。
    // 組み合わせると、1 文字入力されるまでブロックし、
    // 入力された 1 文字を即座に返す。
    rawMode.c_cc[VMIN] = 1;
    rawMode.c_cc[VTIME] = 0;

    // 入力をフラッシュし、新しい raw 入力設定を適用する
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &rawMode) == -1)
    {
        fprintf(stderr, "Failed to set terminal attributes\n");
    }
}

/*
目的:
    マルチプロセス安全な方法で raw モードを有効にするラッパー関数。
    main() から呼び出され、入力処理用に端末の raw モードをセットアップする。
    Part 2 のクライアントからも呼び出される
*/
void enableRawMode()
{
    pid_t shellGroup = getpgrp();
    pid_t foregroundProcessGroup = tcgetpgrp(STDIN_FILENO);

    // フォアグラウンドでないときに呼び出された場合は raw モードを設定しない
    if (shellGroup != foregroundProcessGroup)
    {
        return;
    }

    // まだ保存されていなければ、後で復元するために元の端末状態を保存する
    saveOriginalTerminalStateOnce();

    initializeRawMode();
    atexit(disableRawMode); // プログラム終了時に raw モードを無効化する
}

/*
目的:
    raw モードに変更される前に保存した元の端末状態を復元する。
    atexit() によりプログラム終了時に呼び出される。
*/
void disableRawMode()
{
    pid_t shellGroup = getpgrp();
    pid_t foregroundProcessGroup = tcgetpgrp(STDIN_FILENO);

    // シェルが現在制御を持っていない場合は raw モード無効化を試みない。
    // 子プロセスが一時的に制御を持っている競合状態で
    // この関数が呼び出されることが多いことが分かった
    if (shellGroup != foregroundProcessGroup)
    {
        return;
    }

    // 入力をフラッシュし元の端末状態を復元する。失敗時はエラーを記録する
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &originalTerminalState) == -1)
    {
        fprintf(stderr, "Attempted raw mode disable when shell doesn't have control\n");
    }
}