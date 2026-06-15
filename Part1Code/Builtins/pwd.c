/*
pwd.c
目的: pwd（作業ディレクトリ表示）組み込みコマンドの実装
作成者: パスコー・セオ・ジェームズ
*/

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "pwd.h"
#include <limits.h> // PATH_MAX 定数用

int executePwdBuiltin(char** arguments)
{
    // PATH_MAX はパス名の最大文字数を定義する
    char workingDirectory[PATH_MAX];

    // 追加引数があっても pwd は動作する（例: 'pwd a'）。
    // これは bash の動作を模倣する

    // getcwd で作業ディレクトリを取得する
    if (getcwd(workingDirectory, sizeof(workingDirectory)) != NULL)
    {
        printf("%s\n", workingDirectory);
    }
    else
    {
        fprintf(stderr, "pwd could not retrieve the current working directory");
        return 1;
    }

    return 0;
}