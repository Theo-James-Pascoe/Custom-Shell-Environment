/*
separatorConstants.h
目的: コマンド区切り文字定数の定義
作成者: パスコー・セオ・ジェームズ
*/

#ifndef SEPARATOR_CONSTANTS_H
#define SEPARATOR_CONSTANTS_H

// これらの区切り文字定数に extern const パターンを使うと、
// 特に command.c/h 全体で不要な複雑さになることが分かった。
// ここでは #define を使うのが最も信頼性の高い方法だった。
#define PIPE_SEPARATOR "|"
#define CONCURRENT_SEPARATOR "&"
#define SEQUENTIAL_SEPARATOR ";"
#define PIPE_SEPARATOR "|"

#endif // SEPARATOR_CONSTANTS_H