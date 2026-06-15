/*
terminalHosting.c
目的: 疑似端末上でのシェルホスティングの実装
作成者: パスコー・セオ・ジェームズ
*/

#include <sys/types.h> // pid_t用
#include <stdio.h>
#include <stdlib.h> // exit()用
#include <signal.h> // SIGKILL用
#include <pty.h> // forkpty用
#include <sys/wait.h> // waitpid()用
#include <unistd.h> // close()用
#include "../CommonFunctionality/shellClientProxyService.h"
#include "shellTypeConstants.h"

void hostTerminal(int clientSocket, int shellType) 
{
    int shellFileDescriptor;
    pid_t childProcess = forkpty(&shellFileDescriptor, NULL, NULL, NULL);
    
    if (childProcess < 0) // forkpty に失敗した場合、接続を閉じる
    {
        perror("Error with forkpty");
        close(clientSocket);
        exit(1);
    }

    if (childProcess == 0) // 子プロセス: exec でシェルを起動する
    {
        // 必要に応じて execl / execlp の引数を調整する
        if (shellType == SHELL_TYPE_BASH)
        {
            // bash 起動時に --noprofile --norc を付けると、講義の課題範囲では副作用が少なく、通信が簡素になる
            execlp("/bin/bash", "bash", "--noprofile", "--norc", NULL);
            fprintf(stderr, "Error with execlp, returned while executing bash");
        }
        else if (shellType == SHELL_TYPE_CUSTOM)
        {
            execl("../../Part1Code/main", "main", NULL);
            fprintf(stderr, "Error with execl, returned while executing custom shell");
        }
        else
        {
            fprintf(stderr, "Unknown shell type received in child process");
        }

        _exit(1);
    }

    // forkpty 成功かつ親プロセス側の処理
    shellClientProxyService(clientSocket, shellFileDescriptor);

    // プロキシサービス終了時（接続終了など）のクリーンアップ
    close(clientSocket);
    close(shellFileDescriptor);
    waitpid(childProcess, NULL, 0);
}
