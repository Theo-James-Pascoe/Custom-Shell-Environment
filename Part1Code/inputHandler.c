/*
inputHandler.c
目的: 端末入力処理の中核機能の実装
作成者: パスコー・セオ・ジェームズ
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h> // strlen() 用
#include "inputHandler.h"
#include "inputKeyBehaviors.h"

/*
目的:
    端末行表示を再描画する。入力内容が変更されるたびに、
    inputHandler.c 内または inputKeyBehaviors.c の入力動作から呼び出される
パラメータ:
    terminalPrompt: 現在の端末プロンプト（例: $）
    inputBuffer: 現在の入力行
    cursorPosition: カーソルの現在位置
*/
void redrawLine(const char *terminalPrompt, const char *inputBuffer, int cursorPosition)
{
    // strlen の戻り値を int にキャストして入力バッファ内の文字数を測定する
    int bufferLength = (int)strlen(inputBuffer);
    int requiredMovementsTowardsLeft; // カーソルを左へ戻す文字数
    char escapeSequenceBuffer[32]; // ANSI エスケープ序列の組み立て用
    int numberOfBytesWritten; // write するバイト数

    write(STDOUT_FILENO, "\r", 1); // 現在行の先頭に移動する
    write(STDOUT_FILENO, terminalPrompt, strlen(terminalPrompt)); // プロンプトを再出力する
    write(STDOUT_FILENO, inputBuffer, strlen(inputBuffer)); // 入力バッファの内容を出力する
    // 入力バッファより後に残っている内容を消去する ANSI コード
    write(STDOUT_FILENO, "\x1b[K", 3);

    // バッファ全体を出力した後、カーソルが正しい位置に来るために
    // 左へ移動すべき文字数を求める
    requiredMovementsTowardsLeft = bufferLength - cursorPosition;

    if (requiredMovementsTowardsLeft > 0)
    {
        // カーソル位置が合うよう、左へ移動するエスケープを出力する
        numberOfBytesWritten = snprintf(escapeSequenceBuffer, sizeof(escapeSequenceBuffer), "\x1b[%dD", requiredMovementsTowardsLeft);
        write(STDOUT_FILENO, escapeSequenceBuffer, numberOfBytesWritten);
    }
}

/*
目的:
    Enter が押されるまでキー入力/入力処理を振り分ける主要な入力処理ループとして機能する。
    main() から呼び出され、ユーザーの入力を取得する
パラメータ:
    inputBuffer: ユーザーの入力内容が他の部分で使用するために書き込まれるバッファ
    maxInputBufferLength: 入力バッファに格納可能な最大文字数
    commandHistory: 以前実行されたコマンドを含む配列
    historyCount: 履歴内のコマンド数
*/
void handleInput(char* inputBuffer, int maxInputBufferLength, char* commandHistory[], int* historyCount)
{
    int cursorPosition = 0; // カーソル位置を行の先頭に初期化する
    int historyIndex = -1; // 履歴ナビゲーションで現在選択中の履歴なしに設定する
    char inputCharacter; // 入力された文字
     // 取得した ANSI 矢印キーコードの、押された矢印を示す部分
    char arrowKeyInputCode[2];
    ssize_t lineLength; // 入力された行の長さ
    const char* terminalPrompt = getenv("TERMINALPROMPT"); // シェルプロンプトを取得する
    
    memset(inputBuffer, 0, maxInputBufferLength); // 入力バッファをクリアする

    // 端末プロンプトを取得できなかった場合、デフォルトに設定する
    if (!terminalPrompt)
    {
        terminalPrompt = "$ ";
    }

    // 初期プロンプト表示。main がすでにプロンプトを出力しているが、安全のためここでも行う
    redrawLine(terminalPrompt, inputBuffer, cursorPosition);

    while (1)
    {
        // キー入力を待ち、読み取る。
        // raw モード（VMIN=1）により 1 文字ずつブロックして読み取る
        lineLength = read(STDIN_FILENO, &inputCharacter, 1);
        
        if (lineLength <= 0) // 何も読み取れなかった場合、次の反復へ
        {
            continue;
        }

        if (inputCharacter == '\n' || inputCharacter == '\r') // Enter が押された場合
        {
            // 呼び出し元へ戻り、編集済みの inputBuffer を渡す
            write(STDOUT_FILENO, "\n", 1);
            return;
        }

        if (inputCharacter == 127 || inputCharacter == '\b') // バックスペースまたは Delete
        {
            backspaceBehavior(inputBuffer, &cursorPosition, terminalPrompt);
            continue;
        }

        if (inputCharacter == 27) // 矢印キーの ANSI コードは "27" で始まる
        {
            // ANSI 矢印キーコードの "[" と "A-D" 部分の
            // さらに 2 バイトの読み取りを試みる
            if (read(STDIN_FILENO, &arrowKeyInputCode, 2) != 2)
            {
                continue;
            }

            if (arrowKeyInputCode[0] == '[') // "27" の後、矢印キーの ANSI コードには "[" がある
            {
                if (arrowKeyInputCode[1] == 'A') // 上矢印
                {
                    upArrowBehavior(inputBuffer, commandHistory, historyCount, &historyIndex, &cursorPosition, maxInputBufferLength, terminalPrompt);
                    continue;
                }
                else if (arrowKeyInputCode[1] == 'B') // 下矢印
                {
                    downArrowBehavior(inputBuffer, commandHistory, historyCount, &historyIndex, &cursorPosition, maxInputBufferLength, terminalPrompt);
                    continue;
                }
                else if (arrowKeyInputCode[1] == 'C') // 右矢印
                {
                    rightArrowBehavior(inputBuffer, &cursorPosition);
                    continue;
                }
                else if (arrowKeyInputCode[1] == 'D') // 左矢印
                {
                    leftArrowBehavior(&cursorPosition);
                    continue;
                }
            }

            continue;
        }

        if (inputCharacter >= 32 && inputCharacter <= 126) // 表示可能文字
        {
            printableCharacterBehavior(inputCharacter, inputBuffer, &cursorPosition, maxInputBufferLength, terminalPrompt);
            continue;
        }

        // その他の入力/入力コードはすべて無視する
    }
}