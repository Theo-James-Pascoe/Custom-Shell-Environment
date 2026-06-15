/*
history.c
目的: history（履歴表示）組み込みコマンドの実装
作成者: パスコー・セオ・ジェームズ
*/

#include <stdio.h>
#include <string.h>
#include "history.h"
#include "../commandLineConstants.h" // MAX_LINE_LENGTH 用

int executeHistoryBuiltin(char** arguments)
{
    FILE* filePointer = fopen("shellCommandHistory.txt", "r");
    char fileLine[MAX_LINE_LENGTH];
    int currentLineNumber = 1;

    if (!filePointer)
    {
        perror("Unable to open the history file during history builtin command");
        return 1;
    }

    while (fgets(fileLine, sizeof(fileLine), filePointer) != NULL)
    {
        // 改行を除去してコマンドを出力する
        fileLine[strcspn(fileLine, "\n")] = 0;
        printf("Command %d: %s\n", currentLineNumber, fileLine);
        currentLineNumber++;
    }

    fclose(filePointer);

    return 0;
}