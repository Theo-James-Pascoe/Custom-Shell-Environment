/*
commandLineProcessor.h
目的: コマンドライン処理の宣言
作成者: パスコー・セオ・ジェームズ & エリック・グジェスコフ
*/

#ifndef COMMANDLINEPROCESSOR_H
#define COMMANDLINEPROCESSOR_H
#include <sys/types.h>

#include "command.h"

void processCommand(Command* commandToProcess, int shellFileDescriptor, pid_t shellPgid);

 #endif