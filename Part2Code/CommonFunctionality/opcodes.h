/*
opcodes.h
目的: クライアント・サーバー通信プロトコルのオペコード定義
作成者: パスコー・セオ・ジェームズ
*/

#ifndef OPCODES_H
#define OPCODES_H

// 講義で教わった方針に合わせ、オペコードはここで #define により定義している
// 講義の Part2 課題のテストでも、オペコード実装には #define が最も確実な方法であることが確認された
#define OPCODE_USERNAME 100
#define OPCODE_PASSWORD 200
#define OPCODE_LOGIN_FAIL 300
#define OPCODE_LOGIN_SUCCESS 301

#endif // OPCODES_H
