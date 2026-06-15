/*
clientLoginHandler.c
目的: クライアントログイン認証の実装
作成者: パスコー・セオ・ジェームズ
*/

#include <sys/types.h> // ssize_t用
#include <stdlib.h> // exit()用
#include <unistd.h> // write()用
#include <string.h> // strlen()用
#include "clientLoginHandler.h"
#include "../CommonFunctionality/opcodes.h"
#include "../../Part1Code/commandLineConstants.h"

const int UNIQUE_ACCOUNTS_COUNT = 2;

// 利用可能なアカウント（講義で要求されたテストアカウントを含む）
const Account REGISTERED_ACCOUNTS[] = 
{
    {"test", "test"},
    {"admin", "pass"}
};

void promptCredential(int clientSocket, char* credentialOutputBuffer, int credentialInputBufferSize, const int credentialOpcode)
{
    char clientInputBuffer[MAX_LINE_LENGTH];
    ssize_t numberOfCharactersReceived;

    if (write(clientSocket, &credentialOpcode, sizeof(credentialOpcode)) < 0)
    {
        close(clientSocket);
        exit(1);
    }

    // 読み取ったバイト数を確認し、0 以下なら終了する
    numberOfCharactersReceived = read(clientSocket, clientInputBuffer, sizeof(clientInputBuffer)-1);

    if (numberOfCharactersReceived <= 0)
    {
        close(clientSocket);
        exit(1);
    }
    
    // 取得した文字列をヌル終端する
    clientInputBuffer[numberOfCharactersReceived] = '\0';
    
    // 文字列から改行文字およびキャリッジリターンをすべて除去する
    clientInputBuffer[strcspn(clientInputBuffer, "\r\n")] = '\0';

    
    // 入力文字列を出力バッファへ、ヌル終端付きでコピーする
    strncpy(credentialOutputBuffer, clientInputBuffer, credentialInputBufferSize - 1);
    credentialOutputBuffer[credentialInputBufferSize - 1] = '\0';
}

/* シンプルな平文認証 */
int authenticateLoginAttempt(const char* usernameInput, const char* passwordInput) 
{
    // 全ユーザーを走査し、一致する認証情報が見つかればログイン成功コードを返す
    for (int i = 0; i < UNIQUE_ACCOUNTS_COUNT; ++i) 
    {
        if (strcmp(usernameInput, REGISTERED_ACCOUNTS[i].username) == 0 && strcmp(passwordInput, REGISTERED_ACCOUNTS[i].password) == 0) 
        {
            return OPCODE_LOGIN_SUCCESS;
        }
    }

    return OPCODE_LOGIN_FAIL;
}

int handleClientLogin(int clientSocket)
{
    char username[MAX_LINE_LENGTH];
    char password[MAX_LINE_LENGTH];
    int loginResultOpcode; // ログイン試行の結果を表すオペコード

    promptCredential(clientSocket, username, MAX_LINE_LENGTH, OPCODE_USERNAME);
    promptCredential(clientSocket, password, MAX_LINE_LENGTH, OPCODE_PASSWORD);

    loginResultOpcode = authenticateLoginAttempt(username, password);

    return loginResultOpcode;
}
