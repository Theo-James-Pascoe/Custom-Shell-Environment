/*
client.c
目的: リモートシェルサーバー接続のクライアント側 main およびロジック
作成者: パスコー・セオ・ジェームズ
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <arpa/inet.h>
#include "../CommonFunctionality/opcodes.h"
#include "../CommonFunctionality/shellClientProxyService.h"
#include "../../Part1Code/terminalStateHandler.h"
#include "../../Part1Code/commandLineConstants.h"

#define PORT 40320

int handleLoginToServer(int serverSocket, char* buffer)
{
    ssize_t numberOfBytesRead; // サーバーから受信したバイト数
    int receivedOpcode;
    char inputBuffer[MAX_LINE_LENGTH]; // サーバーへ送信する内容を格納する入力バッファ
    inputBuffer[0] = '\0';

    while (1) 
    {
        // サーバーからオペコードを読み取る
        numberOfBytesRead = read(serverSocket, &receivedOpcode, sizeof(receivedOpcode));
        
        // 接続が閉じられた場合はエラーを表示する
        if (numberOfBytesRead <= 0)
        {
            close(serverSocket);
            fprintf(stderr, "server closed\n");
            exit(1);
        }


        // ユーザーから認証情報を読み取り、サーバーへ送信する
        if (receivedOpcode == OPCODE_USERNAME)
        {
            printf("Username: ");
            fflush(stdout);

            if (fgets(inputBuffer, sizeof(inputBuffer), stdin) == NULL)
            {
                close(serverSocket);
                exit(1);
            }
            write(serverSocket, inputBuffer, strlen(inputBuffer));
        }
        else if (receivedOpcode == OPCODE_PASSWORD)
        {
            printf("Password: ");
            fflush(stdout);

            if (fgets(inputBuffer, sizeof(inputBuffer), stdin) == NULL)
            {
                close(serverSocket);
                exit(1);
            }
            write(serverSocket, inputBuffer, strlen(inputBuffer));
        }
        else if (receivedOpcode == OPCODE_LOGIN_SUCCESS)
        {
            return 1;
        }
        else if (receivedOpcode == OPCODE_LOGIN_FAIL)
        {
            return 0;
        }
    }
}

int main(int argc, char* argv[])
{
    int serverSocket; // サーバーへの接続ソケット
    struct sockaddr_in serverAddress; // サーバーのアドレス情報
    char buffer[MAX_LINE_LENGTH];
    char* serverIp = "127.0.0.1"; // デフォルトでは 127.0.0.1（localhost）を使用する

    if (argc==2)
    {
        serverIp = argv[1];
    }

    // 接続用に IPv4 の TCP クライアントソケットを作成し、失敗時は終了する
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0)
    {
        perror("socket");
        fprintf(stderr, "Error getting server socket\n");
        exit(1);
    }

    // サーバーアドレスを設定する
    memset(&serverAddress, 0, sizeof(serverAddress)); // サーバーアドレス構造体を 0 埋めする
    serverAddress.sin_family = AF_INET; // アドレスファミリをIPv4に設定する
    serverAddress.sin_port = htons(PORT); // htons()でポート番号をネットワークバイトオーダーに変換する

    if (inet_pton(AF_INET, serverIp, &serverAddress.sin_addr) <= 0)
    {
        fprintf(stderr, "Invalid IP address set to connect to\n");
        exit(1);
    }

    // サーバーへの接続を試み、失敗時はエラーを記録する
    if (connect(serverSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress)) < 0) 
    {
        perror("Error with connecting to server\n");
        close(serverSocket);
        exit(1);
    }

    // サーバーへのログインを試み、失敗時は接続を閉じて終了する
    if (!handleLoginToServer(serverSocket, buffer))
    {
        fprintf(stderr, "Login failed\n");
        
        close(serverSocket);
        exit(1);
    }

    enableRawMode();
    shellClientProxyService(STDIN_FILENO, serverSocket);
    disableRawMode();

    close(serverSocket);
    exit(0);
}
