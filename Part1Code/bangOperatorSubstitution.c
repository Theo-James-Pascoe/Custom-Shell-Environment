/*
bangOperatorSubstitution.c
目的: ! 演算子置換処理の実装
作成者: パスコー・セオ・ジェームズ
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "bangOperatorSubstitution.h"
#include "commandLineConstants.h"
#include "separatorConstants.h"

const int BANG_NOT_FOUND = 0;
const int BANG_SUCCESS = 1;
const int BANG_ERROR = -1;

const int EXPRESSION_CONTINUES = 0;
const int EXPRESSION_END = 1;

/*
目的:
    置換対象の ! 式の種類を判定し、置換を実行する
パラメータ:
    expression: "!" で始まり置換対象となる式。ここに渡される時点で ! は除去済み
    outputBuffer: 置換結果を書き込む出力バッファ
    commandHistory: ! 置換が検索する履歴内のコマンド
    historyCount: 履歴内のコマンド数
戻り値:
    置換が成功した場合は BANG_SUCCESS コード、失敗した場合は BANG_ERROR
*/
int substituteSingleBang(const char *expression, char *outputBuffer, char *commandHistory[], int historyCount)
{
    int targetHistoryIndex; // !<履歴インデックス> の場合に置換で参照する履歴インデックス

    if (historyCount == 0) // 置換に利用できる履歴がない場合は stderr に通知し BANG_ERROR を返す
    {
        fprintf(stderr, "No history available for ! substitution\n");
        return BANG_ERROR;
    }

    // expression は最初の ! を除去した状態で受け取るため、除去後も expression が !
    // と等しい場合は、ユーザーが !! を入力したことを示す
    if (strcmp(expression, "!") == 0) // !! の場合
    {
        strcpy(outputBuffer, commandHistory[historyCount - 1]); // 直前のコマンドを出力バッファにコピーする
        return BANG_SUCCESS;
    }

    // 式の最初の文字が数字なら、!<履歴インデックス> 置換の対象となる
    if (isdigit(expression[0])) // !<履歴インデックス> の場合
    {
        targetHistoryIndex = atoi(expression); // 式を int 型の履歴インデックスに変換する
        if (targetHistoryIndex < 1 || targetHistoryIndex > historyCount) // 変換が無効な場合はエラーログを出して BANG_ERROR を返す
        {
            fprintf(stderr, "No such command: !%d\n", targetHistoryIndex);
            return BANG_ERROR;
        }

        // 履歴インデックス位置のコマンドを出力バッファにコピーして BANG_SUCCESS を返す
        strcpy(outputBuffer, commandHistory[targetHistoryIndex - 1]); // -1 で 0 始まりのインデックスに変換する
        return BANG_SUCCESS;
    }

    // 残る最後のケースは !<文字列> の場合
    for (int i = historyCount - 1; i >= 0; i--) // 最も最近の一致を見つけるため、履歴を逆順に走査する
    {
        // 履歴内のコマンドが式の値で始まる場合、出力バッファにコピーして BANG_SUCCESS を返す
        if (strncmp(commandHistory[i], expression, strlen(expression)) == 0)
        {
            strcpy(outputBuffer, commandHistory[i]);
            return BANG_SUCCESS;
        }
    }

    // !<文字列> の場合、式で始まるコマンドが見つからなかったことをログに記録して return する
    fprintf(stderr, "No command starts with '%s'\n", expression);

    return BANG_ERROR;
}

/*
目的:
    式内の現在の文字が式の終端を示すかどうかを判定する。
    extractBangExpression() から呼び出される。
パラメータ:
    currentCharacter: 確認対象の式内の現在の文字
戻り値:
    文字が終端文字なら EXPRESSION_END、それ以外なら EXPRESSION_CONTINUES
*/
int determineExpressionEnd(char currentCharacter)
{
    // 式の終端になり得る区切り文字を定義する
    const char* separators[3] = {PIPE_SEPARATOR, CONCURRENT_SEPARATOR, SEQUENTIAL_SEPARATOR};
    size_t numberOfSeparators = sizeof(separators) / sizeof(separators[0]);

    
    // 現在の文字が空白、>、< のいずれかなら式は終了する
    if (isspace((unsigned char)currentCharacter) || currentCharacter == '>' || currentCharacter == '<')
    {
        return EXPRESSION_END;
    }

    // 現在の文字がいずれかの区切り文字なら式は終了する
    for (size_t i = 0; i < numberOfSeparators; i++)
    {
        if (currentCharacter == separators[i][0])
        {
            return EXPRESSION_END;
        }
    }

    return EXPRESSION_CONTINUES;
}

/*
目的:
    ! に続く式を抽出し、その過程で入力行を ! より前の部分と
    式の終端までの ! より後の部分に分割する。substituteFirstBangInLine() から呼び出される
パラメータ:
    inputLine: 置換対象の入力行
    bangPosition: 入力行内の ! 文字の位置を示すポインタ
    preBangLineBuffer: ! より前のテキストが書き込まれる出力バッファ
    extractedExpressionBuffer: ! に続く式が書き込まれる出力バッファ。
                               厳密には、! より後から式の終端文字までのすべて。
戻り値:
    成功時 BANG_SUCCESS、式が空なら BANG_ERROR
*/
int extractBangExpression(const char* inputLine, const char* bangPosition, char* preBangLineBuffer, char* extractedExpressionBuffer)
{
    const char* expressionStart; // ! の後の式の開始位置
    const char* expressionEnd; // ! の後の式の終了位置
    size_t expressionLength; // 開始位置と終了位置間の式の長さ
    size_t preBangLineLength = bangPosition - inputLine; // ! までの行の長さ

    strncpy(preBangLineBuffer, inputLine, preBangLineLength); // ! より前の内容をすべてバッファにコピーする
    preBangLineBuffer[preBangLineLength] = '\0'; // ! より前の行バッファを NULL 終端する

    expressionStart = bangPosition + 1; // 式の開始位置を ! の次の位置に設定する
    expressionEnd = expressionStart;

    // 式の終端位置を見つける
    while (*expressionEnd && determineExpressionEnd(*expressionEnd) != EXPRESSION_END)
    {
        expressionEnd++;
    }

    expressionLength = expressionEnd - expressionStart;

    if (expressionLength == 0) // 式が空（! の後に何もない）の場合はエラーコードを返す
    {
        return BANG_ERROR;
    }

    // 計算した開始位置と長さを用いて式を出力バッファにコピーし、NULL 終端する
    strncpy(extractedExpressionBuffer, expressionStart, expressionLength);
    extractedExpressionBuffer[expressionLength] = '\0';

    return BANG_SUCCESS;
}

/*
目的:
    1 回の置換パスが完了した後の、入力行の最終版を構築する。
    substituteFirstBangInLine() から呼び出される
パラメータ:
    preBangLine: ! があった位置までの入力行
    substitutedExpression: ! 式の置換結果（履歴から取得した文字列）
    postExpressionLine: 置換された ! 式の後の入力行の残り
    outputBuffer: 構築された行が書き込まれるバッファ
*/
void makeOutputLine(const char* preBangLine, const char* substitutedExpression, const char* postExpressionLine, char* outputBuffer) 
{
    // 置換後の入力行を snprintf で組み立てる
    snprintf(outputBuffer, MAX_LINE_LENGTH, "%.99s%.99s%.99s", preBangLine, substitutedExpression, postExpressionLine);
}

/*
目的:
    入力行内の最初の ! を 1 件置換する
パラメータ:
    inputLine: 置換可能な ! を検索する入力行
    outputBuffer: 最初の ! が置換された後の入力行を含む出力バッファ
    commandHistory: 検索対象のコマンド履歴配列
    historyCount: 履歴内のコマンド数
戻り値:
    ! 置換が成功した場合は BANG_SUCCESS、! がなかった場合は BANG_NOT_FOUND、
    ! 式または置換処理に問題があった場合は BANG_ERROR
*/
int substituteFirstBangInLine(const char* inputLine, char* outputBuffer, char* commandHistory[], int historyCount)
{
    const char* bangPosition = strchr(inputLine, '!'); // 行内の最初の ! の位置を見つける
    char preBangLine[MAX_LINE_LENGTH]; // ! までの行
    char substitutedExpression[MAX_LINE_LENGTH]; // ! 式の置換結果（履歴から取得した文字列）
    char postExpressionLine[MAX_LINE_LENGTH];  // ! 式の後の残りの行
    int extractionStatus; // ! 式抽出の成功状態
    int substitutionStatus; // ! 式置換の成功状態

    if (!bangPosition) // 行に ! がなかった場合、見つからなかったコードを返し、入力行は変更しない
    {
        strcpy(outputBuffer, inputLine);
        return BANG_NOT_FOUND;
    }

    // ! 式の抽出を試み、抽出に失敗した場合はエラーをログに記録する
    extractionStatus = extractBangExpression(inputLine, bangPosition, preBangLine, postExpressionLine);

    if (extractionStatus == BANG_ERROR)
    {
        fprintf(stderr, "Invalid ! syntax. Note ! is a shell-reserved character\n");
        strcpy(outputBuffer, inputLine);
        return BANG_ERROR;
    }

    // 抽出した ! 式の置換を試みる。置換処理でエラーが発生した場合、
    // または置換後の式が空の場合はエラーコードを返してログに記録する。
    // 後者は予期しない動作を防ぎ、bash の動作を模倣するため
    substitutionStatus = substituteSingleBang(postExpressionLine, substitutedExpression, commandHistory, historyCount);

    if (substitutionStatus == BANG_ERROR || strlen(substitutedExpression) == 0)
    {
        fprintf(stderr, "Substituting !%s resulted in empty expression\n", postExpressionLine);
        strcpy(outputBuffer, inputLine);
        return BANG_ERROR;
    }

    // 置換された式を含む最終出力行を構築する
    makeOutputLine(preBangLine, substitutedExpression, bangPosition + 1 + strlen(postExpressionLine), outputBuffer);

    return BANG_SUCCESS;
}

/*
目的:
    置換が行われた場合、! 置換後の入力をエコーする。これは ! 入力の bash の動作を模倣する
パラメータ:
    originalInput: 置換チェック前の元の入力行
    determinedOutput: すべての置換チェック後の入力行
*/
void echoSubstitutedInput(const char* originalInput, const char* determinedOutput)
{
    // 元の入力と置換後の入力が異なる場合、置換が行われたことを意味し、
    // 置換結果を表示する（bash のヒストリ展開表示に相当）
    if (strcmp(originalInput, determinedOutput) != 0)
    {
        printf("%s\n", determinedOutput);
        fflush(stdout);
    }
}

/*
目的:
    行内の ! を含むすべての式を置換する。最終的な置換後の行は outputBuffer に格納される
パラメータ:
    inputLine: ユーザーが入力した置換対象の行
    outputBuffer: ! 置換後の状態の行を含むバッファ
    commandHistory: ! 置換が検索する履歴内のコマンド
    historyCount: 履歴内のコマンド数
戻り値:
    無効な ! 式がなければ BANG_SUCCESS、それ以外は BANG_ERROR
*/
int substituteBangOperators(const char* inputLine, char* outputBuffer, char* commandHistory[], int historyCount)
{
    // これらの一時バッファは、完全な置換後の行が形成されるまで
    // 入力行が上書きされないようにするために使用される。この予防策はエラーが起きにくいことが分かった
    char temporaryInputBuffer[MAX_LINE_LENGTH];
    char temporaryOutputBuffer[MAX_LINE_LENGTH];
    int substitutionResult = BANG_SUCCESS; // ! 置換試行の結果コード

    strcpy(temporaryInputBuffer, inputLine);

    // 行全体を走査し、反復ごとに最初に見つかった ! を 1 つずつ置換する
    while (substitutionResult == BANG_SUCCESS) 
    {
        substitutionResult = substituteFirstBangInLine(temporaryInputBuffer, temporaryOutputBuffer, commandHistory, historyCount);
        strcpy(temporaryInputBuffer, temporaryOutputBuffer); // 次の置換ループの準備
    }

    if (substitutionResult == BANG_ERROR) // ループが ! 関連のエラーで終了した場合、エラー状態を返す
    {
        return BANG_ERROR;
    }

    // 置換後の行を出力バッファにコピーし、プログラムの他の部分で使用できるようにする
    strcpy(outputBuffer, temporaryInputBuffer);
    echoSubstitutedInput(inputLine, outputBuffer); // 実際に置換が行われた場合のみエコーする

    return BANG_SUCCESS;
}