/*
command.h
目的: コマンド分割および Command 型の宣言
作成者: パスコー・セオ・ジェームズ & エリック・グジェスコフ
*/

#ifndef COMMAND_H
#define COMMAND_H

struct CommandStruct {
   int first;          // トークン配列内で当該コマンドの先頭インデックス
   int last;           // トークン配列内で当該コマンドの末尾インデックス
   char *separator;	       // コマンドに続く区切り文字。 "|", "&", ";" のいずれかでなければならない
   char **argv;       // コマンドを構成するトークンの配列
   char *stdin_file;   // NULL でなければ、標準入力のリダイレクト元ファイル名
   char *stdout_file;  // NULL でなければ、標準出力のリダイレクト先ファイル名
   char *stderr_file;
   int pipeReadFileDescriptor;
   int pipeWriteFileDescriptor;
};

typedef struct CommandStruct Command;  // コマンド型


// 目的:
//		配列 "token" のトークンリストを一連のコマンドに分割し、
//		配列 "command" に格納する。
// 
// 戻り値:
//		1) 成功時: 見つかったコマンド数（正の整数）
//		2) 配列 "command" が小さすぎる場合は -1。
//		3) トークンリストに次の構文エラーがある場合は < -1。
//			a) -2: 2 つの連続するコマンド区切り文字で区切られている
//			b) -3: 最初のトークンがコマンド区切り文字である
//			c) -4: 最後のコマンドの後にコマンド区切り文字 "|" が続く
//
// 前提:
//		配列 "command" には少なくとも MAX_NUM_COMMANDS 個の要素が必要
//
//  注記:
//		1) 最後のコマンドの後には "&", ";", または何も付かない場合がある。
//		   何も付かない場合は ";" が続くものとみなす。
// 
int separateCommands(char *token[], Command command[]);


#endif