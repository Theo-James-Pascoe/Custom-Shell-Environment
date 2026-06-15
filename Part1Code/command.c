/*
command.c
目的: コマンド分割の実装
作成者: パスコー・セオ・ジェームズ & エリック・グジェスコフ
*/

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "command.h"
#include "separatorConstants.h"

// トークンがコマンド区切り文字なら 1 を返す
// それ以外なら 0 を返す
//
int isSeparator(char *token)
{
    int index = 0;
    char *commandSeparators[4] = {PIPE_SEPARATOR, CONCURRENT_SEPARATOR, SEQUENTIAL_SEPARATOR, NULL};

    while (commandSeparators[index] != NULL) {
        if (strcmp(commandSeparators[index], token) == 0) { // トークンはコマンド区切り文字
            return 1; 
        } 
        ++index;
    }
    
    return 0;
}

// 1 つのコマンド構造体に詳細を設定する
//
void fillCommandStructure(Command *commandPointer, int first, int last, char *separator)
{
     commandPointer->first = first; 
     commandPointer->last = last - 1;
     commandPointer->separator = separator; 

     commandPointer->stdin_file = NULL;
     commandPointer->stdout_file = NULL;
     commandPointer->stderr_file = NULL;
     commandPointer->argv = NULL;

     commandPointer->pipeReadFileDescriptor = -1;
     commandPointer->pipeWriteFileDescriptor = -1;
}

// コマンド内の標準入出力リダイレクションを処理する
void searchRedirection(char *token[], Command *commandPointer)
{
     int index; 
     for (index=commandPointer->first; index<=commandPointer->last; ++index) {
         if (strcmp(token[index], "<") == 0) {   // 標準入力リダイレクション
              commandPointer->stdin_file = token[index+1];
              ++index;
         } else if (strcmp(token[index], ">") == 0) { // 標準出力リダイレクション
            commandPointer->stdout_file = token[index+1];
            ++index;
         }
         else if (strcmp(token[index], "2>") == 0)
         {
            commandPointer->stderr_file = token[index+1];
            ++index;
         }
     }
}

// execvp 関数用のコマンドライン引数ベクトルを構築する
void buildCommandArgumentArray(char *token[], Command *commandPointer) 
{
     int numberOfTokens = (commandPointer->last - commandPointer->first + 1)    // コマンド内のトークン数
          + 1;                             // argv の最後の要素は NULL でなければならない

     // argv 用のメモリを割り当てる
     commandPointer->argv = (char **) realloc(commandPointer->argv, sizeof(char *) * numberOfTokens);   
     if (commandPointer->argv == NULL) {
         fprintf(stderr, "reallocation failed");
         exit(1);
     }

     // 引数ベクトルを構築する
     int tokenIndex;
     int argvIndex = 0; 
     for (tokenIndex=commandPointer->first; tokenIndex <= commandPointer->last; ++tokenIndex ) {
         if (strcmp(token[tokenIndex], ">") == 0 || strcmp(token[tokenIndex], "<") == 0) // リダイレクション記号 ">" または "<"
             ++tokenIndex;    // 標準入出力リダイレクションをスキップする
         else { // リダイレクション記号ではない
             commandPointer->argv[argvIndex] = token[tokenIndex];
             ++argvIndex;
         }
     }
     commandPointer->argv[argvIndex] = NULL;
}

int separateCommands(char *token[], Command command[])
{
     int index;
     int numberOfTokens;

     // 1. トークン数を求める
     index = 0;
     while (token[index] != NULL) {
        ++index;
     }
     numberOfTokens = index;

     // 2. コマンドラインが空かどうかを確認する
     if (numberOfTokens == 0) {
        return 0;
     }  

     // 3. 最初のトークンがコマンド区切り文字かどうかを確認する
     if (isSeparator(token[0]) == 1) {
        return -3; // 最初のトークンがコマンド区切り文字
     }

     // 4. 最後のトークンを確認し、区切り文字がなければ ";" を追加し、配列を NULL 終端する
     if (isSeparator(token[numberOfTokens-1]) == 0) { // 最後のトークンに区切り文字が含まれていない
          token[numberOfTokens] = SEQUENTIAL_SEPARATOR;
          ++numberOfTokens;
          token[numberOfTokens] = NULL; // 末尾に NULL を置く（token 配列の余裕がある前提）
     }
          
     int first = 0;             // コマンドの最初のトークンを指す
     int last;                  // コマンドの最後のトークンを指す
     char *commandSeparator;    // コマンド末尾のコマンド区切り文字
     int commandIndex = 0;      // コマンドのインデックス

     for (index = 0; index < numberOfTokens; ++index) {
         last = index;
         if (isSeparator(token[index]) == 1) { // コマンド区切り文字である
             commandSeparator = token[index];
             if (first == last) {   // 連続する区切り文字
                 return -2;
             }
             fillCommandStructure(&(command[commandIndex]), first, last, commandSeparator); // command 配列の要素にコマンド情報を設定する
             ++commandIndex;
             first = index + 1; // 次のコマンドの先頭トークン位置に first を進める
         }
     }

     // 最後のコマンドの最後のトークンを確認する
     if (strcmp(token[last], PIPE_SEPARATOR) == 0) { // 最後のトークンがパイプ区切り文字
          return -4;
     } 

     // コマンド数を計算する
     int numberOfCommands = commandIndex;

          // 標準入出力リダイレクションを処理し、コマンドライン引数ベクトルを構築する
     for (index=0; index<numberOfCommands; ++index) {
         searchRedirection(token, &(command[index]));
         buildCommandArgumentArray(token, &(command[index]));
     }
 
     return numberOfCommands; 
}

