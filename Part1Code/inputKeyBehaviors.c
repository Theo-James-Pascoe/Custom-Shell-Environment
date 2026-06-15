/*
inputKeyBehaviors.c
目的: 個別入力動作の実装
作成者: パスコー・セオ・ジェームズ
*/

#include <unistd.h> // STDOUT_FILENO 用
#include <string.h> // strlen() 用
#include "inputHandler.h"

/*
目的:
    履歴を遡ってより古いコマンドで入力行を置き換える
    上矢印入力動作を実行する
パラメータ:
    inputBuffer: 現在入力中の行。内容は履歴の直前のコマンドで置き換えられる
    commandHistory: ナビゲーション対象の履歴内コマンド
    historyCount: 履歴内のコマンド数
    historyIndex: 履歴内で現在選択されているコマンドのインデックス
    cursorPosition: 入力バッファ内のカーソルの現在位置
    maxInputBufferLength: 入力バッファの最大サイズ
    terminalPrompt: 現在の端末プロンプト
*/
void upArrowBehavior(char* inputBuffer, char* commandHistory[], int* historyCount, int* historyIndex, 
    int* cursorPosition, int maxInputBufferLength, const char* terminalPrompt)
{
    if (*historyCount == 0) // 履歴にコマンドがなければ return（移動/置換対象がない）
    {
        return;
    }

    if (*historyIndex == -1) // 未選択なら履歴の末尾（直近）から開始
    {
        *historyIndex = *historyCount - 1;
    }
    else if (*historyIndex > 0) // 選択中ならさらに古い履歴へ移る
    {
        (*historyIndex)--;
    }

    // 現在の履歴インデックス位置のコマンドを入力バッファにコピーし、NULL 終端する
    strncpy(inputBuffer, commandHistory[*historyIndex], maxInputBufferLength - 1);
    inputBuffer[maxInputBufferLength - 1] = '\0';

    // strlen の戻り値を int にキャストしてカーソルを現在のバッファ末尾へ移動し、入力行を再描画する
    *cursorPosition = (int)strlen(inputBuffer);
    redrawLine(terminalPrompt, inputBuffer, *cursorPosition);
}

/*
目的:
    現在の入力行を履歴の次のコマンドで置き換える
    下矢印入力動作を実行する
パラメータ:
    inputBuffer: 現在入力中の行。内容は履歴の次のコマンドで置き換えられる
    commandHistory: ナビゲーション対象の履歴内コマンド
    historyCount: 履歴内のコマンド数
    historyIndex: 履歴内で現在選択されているコマンドのインデックス
    cursorPosition: 入力バッファ内のカーソルの現在位置
    maxInputBufferLength: 入力バッファの最大サイズ
    terminalPrompt: 現在の端末プロンプト
*/
void downArrowBehavior(char* inputBuffer, char* commandHistory[], int* historyCount, int* historyIndex,
    int* cursorPosition, int maxInputBufferLength, const char* terminalPrompt)
{
    // 履歴にコマンドがない、またはユーザーが履歴を閲覧していない場合は早期 return
    if (*historyCount == 0 || *historyIndex < 0)
    {
        return;
    }
    
    if (*historyIndex < *historyCount - 1) // 現在位置より後に履歴にコマンドがある場合
    {
        // 履歴インデックスを 1 増やし、履歴の次のコマンドを
        // NULL 終端付きで入力バッファにコピーする
        (*historyIndex)++;
        strncpy(inputBuffer, commandHistory[*historyIndex], maxInputBufferLength - 1);
        inputBuffer[maxInputBufferLength - 1] = '\0';

        // strlen の戻り値を int にキャストしてカーソルを現在のバッファ末尾へ移動し、入力行を再描画する
        *cursorPosition = (int)strlen(inputBuffer);
        redrawLine(terminalPrompt, inputBuffer, *cursorPosition);
    }
    else // ユーザーはすでに履歴の最後のコマンドにいる
    {
        // 入力行をクリアし、カーソル位置と履歴ナビゲーション状態をリセットする
        inputBuffer[0] = '\0';
        *cursorPosition = 0;
        *historyIndex = -1;
        redrawLine(terminalPrompt, inputBuffer, *cursorPosition);
    }
}


/*
目的:
    入力行内でカーソルを右へ移動する
    右矢印入力動作を実行する
パラメータ:
    inputBuffer: 現在入力中の行
    cursorPosition: 入力バッファ内のカーソルの現在位置
*/
void rightArrowBehavior(char* inputBuffer, int* cursorPosition)
{
    // strlen の戻り値を int にキャストして現在の入力長を取得する
    int currentInputLength = (int)strlen(inputBuffer);
    
    // 行末にまだ達していなければ右へ移動する
    if (*cursorPosition < currentInputLength)
    {
        (*cursorPosition)++;
        write(STDOUT_FILENO, "\x1b[1C", 4);
    }
}

/*
目的:
    入力行内でカーソルを左へ移動する
    左矢印入力動作を実行する
パラメータ:
    cursorPosition: 入力バッファ内のカーソルの現在位置
*/
void leftArrowBehavior(int* cursorPosition)
{
    // 行頭でなければ左へ移動する
    if (*cursorPosition > 0)
    {
        (*cursorPosition)--;
        write(STDOUT_FILENO, "\x1b[1D", 4);
    }
}

/*
目的:
    カーソル左側の文字を削除する
    バックスペース入力動作を実行する
パラメータ:
    inputBuffer: 現在入力中の行
    cursorPosition: 入力バッファ内のカーソルの現在位置
    terminalPrompt: 現在設定されている端末プロンプト
*/
void backspaceBehavior(char* inputBuffer, int* cursorPosition, const char* terminalPrompt)
{
    // strlen の戻り値を int にキャストして現在の入力長を取得する
    size_t currentInputLength = strlen(inputBuffer);
    int deletionTargetPosition = *cursorPosition - 1;

    if (*cursorPosition > 0) // 入力行の先頭にいなければ削除する
    {
        // 削除された文字より後のすべてを 1 文字左へシフトする
        memmove(&inputBuffer[deletionTargetPosition], &inputBuffer[deletionTargetPosition + 1], (currentInputLength - deletionTargetPosition));
        
        // カーソル位置を更新し、削除後の新しい状態を反映するために行を再描画する
        (*cursorPosition)--;
        redrawLine(terminalPrompt, inputBuffer, *cursorPosition);
    }
}

/*
目的:
    表示可能文字を挿入する
    表示可能文字入力動作を実行する
パラメータ:
    inputCharacter: 入力された表示可能文字
    inputBuffer: 現在入力中の行
    cursorPosition: 入力バッファ内のカーソルの現在位置
    maxInputBufferLength: 入力バッファの最大サイズ
    terminalPrompt: 現在の端末プロンプト
*/
void printableCharacterBehavior(char inputCharacter, char* inputBuffer, int* cursorPosition, int maxInputBufferLength, const char* terminalPrompt)
{
    size_t currentInputLength = strlen(inputBuffer);
    // 文字を出力すべき位置を決定する
    int positionToPrintTo = *cursorPosition;

    // 文字を出力する余地がなければ出力を防ぐ
    if (currentInputLength >= maxInputBufferLength - 1)
    {
        return;
    }

    // 末尾の '\0' も含めて 1 文字分右へずらす
    memmove(&inputBuffer[positionToPrintTo + 1], &inputBuffer[positionToPrintTo], (currentInputLength - positionToPrintTo + 1));
    inputBuffer[positionToPrintTo] = inputCharacter; // 位置に文字を挿入する
    
    // カーソル位置を更新し、新しく表示可能になった入力文字を反映するために行を再描画する
    (*cursorPosition)++;
    redrawLine(terminalPrompt, inputBuffer, *cursorPosition);
}