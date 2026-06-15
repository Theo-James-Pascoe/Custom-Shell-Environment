/*
bangOperatorSubstitution.h
目的: ! 演算子置換処理の宣言
作成者: パスコー・セオ・ジェームズ
*/

#ifndef BANG_OPERATOR_SUBSTITUTION_H
#define BANG_OPERATOR_SUBSTITUTION_H

extern const int BANG_NOT_FOUND;
extern const int BANG_SUCCESS;
extern const int BANG_ERROR;

// 提供された履歴配列を用いて ! による履歴置換を行う。
// 置換結果は outputBuffer に書き込まれる。
int substituteBangOperators(const char *inputLine, char *outputBuffer, char *history[], int historyCount);

#endif