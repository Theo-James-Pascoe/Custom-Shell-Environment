/*
pipes.h
目的: パイプ処理の宣言
作成者: エリック・グジェスコフ
*/

#ifndef PIPES_H
#define PIPES_H

#include "command.h"

int isCommandPiped(Command * command);

int hasPipeOutput(Command * command);

int hasPipeInput(Command * command);

int isCommandSeperatorPipeSymbol(Command * command);

void closePipeFileDescriptors(Command * command);

void redirectPipedInputOutput(Command * command);

#endif