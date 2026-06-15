/*
commandLineProcessor.c
目的: 解析済みコマンドラインの実行処理
作成者: パスコー・セオ・ジェームズ & エリック・グジェスコフ
*/

#include <signal.h>
#include <sys/signal.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "separatorConstants.h"
#include "commandLineProcessor.h"
#include "command.h"
#include "streamRedirection.h"
#include "Builtins/cd.h"
#include "Builtins/history.h"
#include "Builtins/prompt.h"
#include "Builtins/pwd.h"
#include "Builtins/exit.h"
#include "pipes.h"
#include "signalHandling.h"
#include <errno.h>

int awaitForegroundChildTermination(pid_t childPid) {
    while (1) {
        pid_t result = waitpid(childPid, (int *)0, 0);
        if (result == childPid) {
            // 子プロセスが正常に終了した
            return 0;
        } else if (result < 0 && errno == EINTR) {
            // waitpid システムコールが中断された。パイプ処理中の sigchld による可能性が高い
            if (getSigchildCaptured() == 1) {
                claimChildren();
            }
            continue;
        } 
        perror("error exiting child process\n");
        return -1;
    }
}


int giveForegroundControl(int shellFileDescriptor, int shellPgid) {
    struct sigaction previousAction;
    struct sigaction ignoreAction;
    ignoreAction.sa_handler = SIG_IGN;
    sigemptyset(&ignoreAction.sa_mask);

    // シェルにフォアグラウンド制御が戻ったときに発生する SIGTTOU シグナルを無視する
    if(sigaction(SIGTTOU, &ignoreAction, &previousAction) < 0) {
        perror("ignore SIGTTOU error\n");
        return -1;
    }

    int controlReturnStatus = tcsetpgrp(shellFileDescriptor, shellPgid);

    // 以前の SIGTTOU シグナル動作を復元する
    if(sigaction(SIGTTOU, &previousAction, NULL) < 0) {
        perror("restore SIGTTOU behaviour error\n");
        return -1;
    }

    // 制御が戻った場合は 0、エラーの場合は -1
    return controlReturnStatus;
}

int isBuiltinThenRun(Command* commandToProcess, int shellFileDescriptor)
{
    // コマンドが組み込みコマンドとして検出・実行されたかどうか。
    // 0 は組み込みコマンドではない、1 は組み込みコマンドであることを示す

    int isBuiltin = 0;

    if (strcmp(commandToProcess->argv[0], "cd") == 0)
    {
        executeCdBuiltin(commandToProcess->argv);
        isBuiltin = 1;
    }
    if (strcmp(commandToProcess->argv[0], "pwd") == 0)
    {
        executePwdBuiltin(commandToProcess->argv);
        isBuiltin = 1;
    }
    if (strcmp(commandToProcess->argv[0], "history") == 0)
    {
        executeHistoryBuiltin(commandToProcess->argv);
        isBuiltin = 1;
    }
    if (strcmp(commandToProcess->argv[0], "prompt") == 0)
    {
        executePromptBuiltin(commandToProcess->argv);
        isBuiltin = 1;
    }
    if (strcmp(commandToProcess->argv[0], "exit") == 0)
    {
        executeExitBuiltin(commandToProcess->argv, shellFileDescriptor);
        isBuiltin = 1;
    }

    return isBuiltin;
}

void processCommand(Command* commandToProcess, int shellFileDescriptor, pid_t shellPgid) {
    pid_t childPid;
    // 区切りが "&" ならバックグラウンド実行
    int isBackground = (strcmp(commandToProcess->separator, CONCURRENT_SEPARATOR) == 0) ? 1 : 0;
    // パイプの読み書き fd のいずれかが設定されていれば 1
    int isPiped = isCommandPiped(commandToProcess);


    char * targetStdin = commandToProcess->stdin_file;
    char * targetStdout = commandToProcess->stdout_file;
    char * targetStderr = commandToProcess->stderr_file;

    // リダイレクション後に復元するため、元のファイル記述子を保持する
    int originalStdin = -1, originalStdout = -1, originalStderr = -1;
    // リダイレクトで開いた fd（復元用に保持）
    int redirectedStdinFileDescriptor = -1, redirectedStdoutFileDescriptor = -1, redirectedStderrFileDescriptor = -1;

    if (isPiped == 0) { // パイプされていない場合、親プロセスが通常のストリームリダイレクションを行う
        redirectStreams(targetStdin, targetStdout, targetStderr, &originalStdin, &originalStdout, &originalStderr, &redirectedStdinFileDescriptor, &redirectedStdoutFileDescriptor, &redirectedStderrFileDescriptor);

        // 非パイプの組み込みコマンドは親でリダイレクトして実行し、fork しない
        if (isBuiltinThenRun(commandToProcess, shellFileDescriptor) == 1) {
            restoreStreams(&originalStdin, &originalStdout, &originalStderr, &redirectedStdinFileDescriptor, &redirectedStdoutFileDescriptor, &redirectedStderrFileDescriptor);
            return;
        }
    }


    if ((childPid = fork()) < 0) { 
      perror("fork error");
      return; // fork 失敗
    } 

    else if (childPid == 0) // ############# 子プロセス専用の処理 ##############
    { // 子プロセス専用の動作

        setpgid(0, 0); // 子プロセスを独自のプロセスグループに入れる 0, 0 == 子プロセス PID をプロセスグループ PID として使用

        // ストリームリダイレクション / パイプ処理の前に出力する
        //printf("\nChild process '%i' executing command '%s'\n", getpid(), commandToProcess->argv[0]); <- これが SIGTTOU を引き起こしている

        if (isPiped == 1) {
            // まずパイプを処理する
            redirectPipedInputOutput(commandToProcess);

            // 次にリダイレクションを行う
            redirectStreams(targetStdin, targetStdout, targetStderr, &originalStdin, &originalStdout, &originalStderr, &redirectedStdinFileDescriptor, &redirectedStdoutFileDescriptor, &redirectedStderrFileDescriptor);

            closePipeFileDescriptors(commandToProcess);

            // 組み込みコマンドがパイプされた場合。パイプされていなければ
            // 以前に実行されているはずなので、この isPiped ブロック内にある必要は
            // 技術的にはないが、明示的に保つ
            if(isBuiltinThenRun(commandToProcess, shellFileDescriptor) == 1) {
                // 実行して終了する
                exit(0);
            }
        }

        // fork したプロセスでコマンドを開始する
        if (execvp(commandToProcess->argv[0], commandToProcess->argv) == -1) {
            perror("failed to start command, command not found.");
            exit(0);
        }

    } 
    else // ################# 親プロセス専用の処理 ###########################
    { 
        if (isBackground == 1) {
            if(setpgid(childPid, childPid) < 0) { // 親プロセスが子を独自のプロセスグループに入れる
                perror("making child a process leader of its process group failed\n");
            }
            // 子プロセス終了確認用の stderr 出力（診断・デバッグ向け）
            printf("Child is running in background with PID: %i\n", childPid); 
            return;
        }

        // パイプ中間段では wait せずに return
        closePipeFileDescriptors(commandToProcess);

        if (hasPipeOutput(commandToProcess) == 1) {
            // パイプの左段（書き込み fd あり）ではここで return
            return; // 親（現在のプロセス）の出力を子にパイプしたので、ここでやることはない
        }

        // フォアグラウンドプロセス専用
        // 端末のフォアグラウンドを子のプロセスグループに渡す
        if (giveForegroundControl(shellFileDescriptor, childPid) < 0) {
            fprintf(stderr, "handing foreground control to child failed\n");
        }
        
        // 子がフォアグラウンドの間、親は printf しない（SIGTTOU 等を避ける）
        // ここで子プロセスがフォアグラウンドで実行される

        // 子プロセスの終了を待つ
        if (awaitForegroundChildTermination(childPid) < 0) {
            fprintf(stderr, "unexpected behaviour stopping foreground process from being reaped/awaited correctly\n");
        }

        // 端末のフォアグラウンドをシェルのプロセスグループに戻す
        if (giveForegroundControl(shellFileDescriptor, shellPgid) < 0) {
            fprintf(stderr, "handing foreground control back to shell failed\n");
        }
        
        if(isPiped == 0) { // 非パイプ時はリダイレクトした stdio を元に戻す
            restoreStreams(&originalStdin, &originalStdout, &originalStderr, &redirectedStdinFileDescriptor, &redirectedStdoutFileDescriptor, &redirectedStderrFileDescriptor);
        }
        
    }
    
    // 子プロセスが終了しない場合の子・親共通処理（例: バックグラウンド子プロセス + 親）
}