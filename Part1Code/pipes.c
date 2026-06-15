/*
pipes.c
目的: コマンド間パイプ接続の実装
作成者: エリック・グジェスコフ
*/

#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <stdio.h>
#include <sys/wait.h>
#include "pipes.h"
#include "separatorConstants.h"

int isCommandPiped(Command * command) {
    return (hasPipeOutput(command) || hasPipeInput(command));
}

void redirectPipedInputOutput(Command * command) {
    if (command->pipeReadFileDescriptor != -1) {
        // 読み取り用 fd が設定されている場合（| の右側）
        dup2(command->pipeReadFileDescriptor, STDIN_FILENO); // 標準入力をパイプの読み取り端に接続する（左コマンドの出力先）
    }
    if (command->pipeWriteFileDescriptor != -1) {
        // 書き込み用 fd が設定されている場合（| の左側）
        dup2(command->pipeWriteFileDescriptor, STDOUT_FILENO); // 標準出力をパイプの書き込み端に接続する（右コマンドの入力元）
    }
}

int hasPipeOutput(Command * command) {
    return command->pipeWriteFileDescriptor != -1;
}

int hasPipeInput(Command * command) {
    return command->pipeReadFileDescriptor != -1;
}

int isCommandSeperatorPipeSymbol(Command * command) {
    return strcmp(command->separator, PIPE_SEPARATOR) == 0;
}

void closePipeFileDescriptors(Command * command) {
    if (command->pipeReadFileDescriptor != -1) {
        close(command->pipeReadFileDescriptor);
    }

    if(command->pipeWriteFileDescriptor != -1) {
        close(command->pipeWriteFileDescriptor);
    }
}

