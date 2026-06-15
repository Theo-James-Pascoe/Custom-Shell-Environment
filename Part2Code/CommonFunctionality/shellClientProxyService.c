/*
shellClientProxyService.c
目的: クライアントソケットとシェル PTY 間 I/O プロキシの実装
作成者: パスコー・セオ・ジェームズ
*/

#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <stdio.h>
#include "../../Part1Code/commandLineConstants.h"
#include "shellClientProxyService.h"

const int CONNECTION_MAINTAINED = 1;
const int CONNECTION_TERMINATED = 0;

int transferOutputtedContent(int sourceFileDescriptor, int destinationFileDescriptor)
{
    char retrievedContent[MAX_LINE_LENGTH]; // 読み取り元から取得したデータを格納するバッファ
    ssize_t numberOfBytesRead = read(sourceFileDescriptor, retrievedContent, sizeof(retrievedContent));

    if (numberOfBytesRead > 0) // データを読み取れた場合、書き込み先へ転送する
    {
        if (write(destinationFileDescriptor, retrievedContent, numberOfBytesRead) <= 0)
        {
            return CONNECTION_TERMINATED; // 書き込み先への書き込みに失敗
        }
    }
    else if (numberOfBytesRead == 0) // 接続が閉じられた
    {
        return CONNECTION_TERMINATED;
    }
    else if (errno != EAGAIN && errno != EWOULDBLOCK)
    {
        if (errno != EIO)
        {
            perror("read pty");
        }

        return CONNECTION_TERMINATED;
    }

    return CONNECTION_MAINTAINED;
}

/*
目的:
    PTY 上で動作するシェルとクライアントを双方向に中継する。
    クライアント入力をシェルへ、シェル出力をクライアントへ転送する
パラメータ:
    clientFileDescriptor: クライアント接続のファイルディスクリプタ
    shellFileDescriptor: forkptyから得られるシェルのファイルディスクリプタ
*/
void shellClientProxyService(int clientFileDescriptor, int shellFileDescriptor)
{
    int connectionStatus = CONNECTION_MAINTAINED;
    // クライアントとシェルのファイルディスクリプタを非ブロッキングで読み書きできるようにする
    fcntl(clientFileDescriptor, F_SETFL, O_NONBLOCK);
    fcntl(shellFileDescriptor, F_SETFL, O_NONBLOCK);

    while (connectionStatus == CONNECTION_MAINTAINED)
    {
        connectionStatus = transferOutputtedContent(clientFileDescriptor, shellFileDescriptor);
        connectionStatus = transferOutputtedContent(shellFileDescriptor, clientFileDescriptor);
    }
}
