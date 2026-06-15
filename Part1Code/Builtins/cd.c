/*
cd.c
目的: cd（ディレクトリ移動）組み込みコマンドの実装
作成者: パスコー・セオ・ジェームズ
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "cd.h"

int executeCdBuiltin(char** arguments)
{
    char* homeDirectory = getenv("HOME");

    // cd に引数が指定されなかった場合、bash の動作を模倣してホームディレクトリに移動する
    if (arguments[1] == NULL)
    {
        if (homeDirectory == NULL)
        {
            perror("Home directory was not set in the environment");
            return 1;
        }

        // ホームディレクトリへの変更を試み、失敗した場合はエラーを記録する
        if (chdir(homeDirectory) != 0)
        {
            perror("Error executing cd command with no additional arguments");
            return 2;
        }
    }
    // 指定されたパスに chdir する
    else // arguments[1] != NULL、つまり cd に引数が与えられた場合
    {
        if (chdir(arguments[1]) != 0) // ディレクトリ変更エラー
        {
            perror("Error executing cd command with additional arguments");
            return 3;
        }
    }

    return 0;
}