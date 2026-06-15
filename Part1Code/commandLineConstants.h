/*
commandLineConstants.h
目的: コマンドライン定数の宣言
作成者: パスコー・セオ・ジェームズ
*/

#ifndef COMMAND_LINE_CONSTANTS_H
#define COMMAND_LINE_CONSTANTS_H

// ここでの extern 使用は大きな複雑さを招かないため、
// 型安全性を確保するために #define 定数よりも好まれる
extern const int MAX_NUM_TOKENS;
extern const int MAX_LINE_LENGTH;
extern const int MAXIMUM_NUMBER_OF_COMMANDS;

#endif // COMMAND_LINE_CONSTANTS_H