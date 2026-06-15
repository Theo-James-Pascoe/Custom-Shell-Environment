/*
prompt.c
目的: prompt（プロンプト変更）組み込みコマンドの実装
作成者: パスコー・セオ・ジェームズ
*/

#include <stdlib.h>
#include <stdio.h> // stderr 用
#include "prompt.h"

int executePromptBuiltin(char** arguments)
{
    // プロンプト引数が空/引数なしの場合はエラーを記録する
    if (arguments[1] == NULL || arguments[1][0] == '\0')
    {
        fprintf(stderr, "Prompt must not be empty. Usage is prompt <new prompt here>");
        return 1;
    }

    setenv("TERMINALPROMPT", arguments[1], 1); // 有効なプロンプトが提供された場合にプロンプトを更新する
    
    return 0;
}