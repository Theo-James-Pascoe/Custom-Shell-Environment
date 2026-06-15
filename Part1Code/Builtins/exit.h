/*
exit.h
目的: exit（シェル終了）組み込みコマンドの宣言
作成者: パスコー・セオ・ジェームズ
*/

#ifndef EXIT_H
#define EXIT_H

#include "../command.h"

int executeExitBuiltin(char** arguments, int shellFileDescriptor);

#endif