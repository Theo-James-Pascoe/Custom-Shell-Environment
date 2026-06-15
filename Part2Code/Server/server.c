/*
server.c
目的: リモートシェルセッションをホストするサーバー側 main およびロジック
作成者: パスコー・セオ・ジェームズ
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/wait.h>
#include <errno.h> // errno用
#include <signal.h>
#include <fcntl.h> // F_SETFD, FD_CLOEXEC用
#include "clientLoginHandler.h"
#include "terminalHosting.h"
#include "shellTypeConstants.h"
#include "../CommonFunctionality/opcodes.h"

#define PORT 40320 // 待ち受けポート

/* ゾンビプロセスの発生を防ぐための SIGCHLD 用シグナルハンドラー */
void reapZombieChildProcesses(int signal) 
{
    while (waitpid(-1, NULL, WNOHANG) > 0) {} // 子プロセスが残らなくなるまで回収を続ける
}

void handleClient(int clientSocket, int shellType) 
{
    int loginResult = handleClientLogin(clientSocket);
    write(clientSocket, &loginResult, sizeof(loginResult));

    if (loginResult == OPCODE_LOGIN_SUCCESS)
    {
        hostTerminal(clientSocket, shellType);
    }

    close(clientSocket);
    exit(0);
}

void acceptConnections(int serverListeningSocket, int shellType)
{
    struct sockaddr_in clientAddress;
    socklen_t clientAddressLength = sizeof(clientAddress);
    pid_t childPid;
    int clientConnectionSocket = -1;

    while (1)
    {
        // クライアントからの接続要求があるまでブロックし、acceptする。第2引数のアドレスにはキャストが必要
        clientConnectionSocket = accept(serverListeningSocket, (struct sockaddr *)&clientAddress, &clientAddressLength);
        
        if (clientConnectionSocket < 0) // accept が失敗した場合（EINTR のときはループを継続する）
        {
            if (errno == EINTR)
            {
                continue;
            }

            perror("accept"); // accept 失敗（EINTR 以外）
            continue;
        }

        childPid = fork(); // クライアント処理用に新しいプロセスをforkする

        if (childPid < 0) // forkに失敗した場合は接続を閉じる
        {
            perror("Error with fork");
            close(clientConnectionSocket);
            continue;
        }
        
        if (childPid == 0) // 子プロセスの動作
        {
            // 子プロセスは接続をacceptしないため、待ち受けソケットを閉じてクライアントを処理する
            close(serverListeningSocket);
            handleClient(clientConnectionSocket, shellType); // この呼び出しは戻らない
        }
        else // 親プロセスは子が処理するため接続済みクライアントを閉じ、引き続きクライアントをacceptする
        {
            close(clientConnectionSocket);
        }
    }
}

int setSocketAsReusable(int socketToSet)
{
    int enableSocketReuse = 1;
    if (setsockopt(socketToSet, SOL_SOCKET, SO_REUSEADDR, &enableSocketReuse, sizeof(enableSocketReuse)) < 0)
    {
        fprintf(stderr, "Setting socket/port as reusable with setsockopt() failed");
        return 0;
    }

    return 1;
}

int main(int argc, char* argv[])
{
    int listeningTCPSocket;
    struct sockaddr_in serverAddress; // bind 用のサーバーアドレス（IP アドレスとポート）
    int shellType = SHELL_TYPE_CUSTOM;

    if (argc == 2 && strcmp(argv[1], "bash") == 0)
    {
        shellType = SHELL_TYPE_BASH;
    }

    signal(SIGCHLD, reapZombieChildProcesses); // ゾンビ子プロセス回収用のシグナルハンドラーを設定する

    // IPv4アドレッシングのTCPサーバーソケットを作成し、失敗時は終了する
    listeningTCPSocket = socket(AF_INET, SOCK_STREAM, 0);
    
    if (listeningTCPSocket < 0)
    {
        perror("socket");
        exit(1);
    }

    // ローカルアドレスおよびポートへバインドする
    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET; // アドレスファミリを IPv4 に設定する
    serverAddress.sin_addr.s_addr = INADDR_ANY; // すべてのインターフェースで待ち受ける
    serverAddress.sin_port = htons(PORT); // htons()でポート番号をネットワークバイトオーダーに変換する

    if (!setSocketAsReusable(listeningTCPSocket))
    {
        close(listeningTCPSocket);
        exit(1);
    }

    // バインドを試み、失敗時（ポートが既に使用中など）は終了する
    // 第2引数のアドレスにはキャストが必要
    if (bind(listeningTCPSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress)) < 0)
    {
        perror("Error with bind");
        close(listeningTCPSocket);
        exit(1);
    }

    // 着信接続を待ち受ける。最大8件のリクエストをキューに積める
    if (listen(listeningTCPSocket, 8) < 0)
    {
        perror("Error with listen");
        close(listeningTCPSocket);
        exit(1);
    }

    if (fcntl(listeningTCPSocket, F_SETFD, FD_CLOEXEC) == -1) 
    {
        perror("fcntl F_SETFD");
        close(listeningTCPSocket);
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    acceptConnections(listeningTCPSocket, shellType); // 接続をacceptし、処理を実行する

    close(listeningTCPSocket); // 安全のため、acceptConnections()が戻った場合は待ち受けソケットを閉じる

    exit(0);
}
