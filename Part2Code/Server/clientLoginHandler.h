/*
clientLoginHandler.h
目的: クライアントログイン認証の宣言
作成者: パスコー・セオ・ジェームズ
*/

#ifndef CLIENT_LOGIN_HANDLER_H
#define CLIENT_LOGIN_HANDLER_H

typedef struct AccountStruct
{
    char username[100];
    char password[100];
} Account;

int handleClientLogin(int clientSocket);

#endif // CLIENT_LOGIN_HANDLER_H
