/*
streamRedirection.c
目的: ストリームリダイレクションの実装
作成者: パスコー・セオ・ジェームズ & エリック・グジェスコフ
*/

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include "streamRedirection.h"

// 標準入力を指定ファイルにリダイレクトする。
// 成功時はオープンした fd を返す（未使用時は各種負のコード）。
int redirectStdin(char* newStdin, int * originalStdin)
{
    int fileDescriptor;

    (*originalStdin) = dup(STDIN_FILENO);

    // 新しい stdin が設定されていなければ、リダイレクションは不要
    if (newStdin == NULL)
    {
        return -2;
    }

    // 新しい stdin を読み取り専用で開く
    // 失敗時は perror してエラーコードを返す
    fileDescriptor = open(newStdin, O_RDONLY);
    if (fileDescriptor < 0)
    {
        perror("Error redirecting stdin");
        return -3;
    }

    // dup2 で標準入力を差し替える
    // 失敗時は perror して fd を閉じ、エラーコードを返す
    if (dup2(fileDescriptor, STDIN_FILENO) < 0)
    {
        perror("Error with dup2 for stdin");
        close(fileDescriptor);
        return -4;
    }
    
    // 後でクリーンアップするため、新しい stdin ストリームのファイル記述子を返す
    return fileDescriptor;
}


// redirectStdin() とほぼ同様
int redirectStdout(char* newStdout, int * originalStdout)
{
    int fileDescriptor;

    (*originalStdout) = dup(STDOUT_FILENO);

    if (newStdout == NULL)
    {
        return -2;
    }

    // 新しい stdout ファイルを書き込み用に開く。存在しなければ作成し、
    // 既に存在すれば切り詰めて上書きする
    fileDescriptor = open(newStdout, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fileDescriptor < 0)
    {
        perror("Error redirecting stdout");
        return -3;
    }

    if (dup2(fileDescriptor, STDOUT_FILENO) < 0)
    {
        perror("Error with dup2 for stdout");
        close(fileDescriptor);
        return -4;
    }

    return fileDescriptor;
}

// redirectStdout() とほぼ同様
int redirectStderr(char* newStderr, int * originalStderr)
{
    int fileDescriptor;

    (*originalStderr) = dup(STDERR_FILENO);

    if (newStderr == NULL)
    {
        return -2;
    }

    fileDescriptor = open(newStderr, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fileDescriptor < 0)
    {
        perror("Error redirecting stderr");
        return -3;
    }

    // stderr を新しいストリームにリダイレクトする。失敗時は -1 を返す
    if (dup2(fileDescriptor, STDERR_FILENO) < 0)
    {
        perror("Error with dup2 for stderr");
        close(fileDescriptor);
        return -4;
    }

    return fileDescriptor;
}

void redirectStreams(char targetStdin[], char targetStdout[], char targetStderr[], int * originalStdin, int * originalStdout, int * originalStderr, int * redirectedStdinFileDescriptor, int * redirectedStdoutFileDescriptor, int * redirectedStderrFileDescriptor) {
    if (targetStdin != NULL) {
        (*redirectedStdinFileDescriptor) = redirectStdin(targetStdin, originalStdin);
    }

    if (targetStdout != NULL) {
        (*redirectedStdoutFileDescriptor) = redirectStdout(targetStdout, originalStdout);
    }

    if (targetStderr != NULL) {
        (*redirectedStderrFileDescriptor) = redirectStderr(targetStderr, originalStderr);
    }
}

void restoreStreams(int * originalStdin, int * originalStdout, int * originalStderr, int * redirectedStdinFileDescriptor, int * redirectedStdoutFileDescriptor, int * redirectedStderrFileDescriptor) {
    restoreStdinStream(originalStdin, redirectedStdinFileDescriptor);
    restoreStdoutStream(originalStdout, redirectedStdoutFileDescriptor);
    restoreStderrStream(originalStderr, redirectedStderrFileDescriptor);
}

void restoreStdinStream(int* originalStdin, int * redirectedStdinFileDescriptor)
{
    if ((*originalStdin) != -1) {
        if ((*redirectedStdinFileDescriptor) >= 0)
        {
            dup2((*originalStdin), STDIN_FILENO);
            close((*redirectedStdinFileDescriptor));
        }

        close((*originalStdin));
    }
}

void restoreStdoutStream(int* originalStdout, int * redirectedStdoutFileDescriptor) {
    if ((*originalStdout) != -1) {
        if ((*redirectedStdoutFileDescriptor) >= 0)
        {
            dup2((*originalStdout), STDOUT_FILENO);
            close((*redirectedStdoutFileDescriptor));
        }
        
        close((*originalStdout));
    }
}

void restoreStderrStream(int * originalStderr, int * redirectedStderrFileDescriptor) 
{
    if ((*originalStderr) != -1) {
        if ((*redirectedStderrFileDescriptor) >= 0)
        {
            dup2((*originalStderr), STDERR_FILENO);
            close((*redirectedStderrFileDescriptor));
        }
        
        close((*originalStderr));
    }
}