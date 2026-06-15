/*
exit.c
目的: exit（シェル終了）組み込みコマンドの実装
作成者: パスコー・セオ・ジェームズ
*/

#include <stdlib.h>
#include <unistd.h> // exit 用
#include "exit.h"

int executeExitBuiltin(char** arguments, int shellFileDescriptor)
{
    close(shellFileDescriptor);
    exit(0);
}