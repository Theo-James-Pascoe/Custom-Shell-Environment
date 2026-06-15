/*
inputHandler.h
目的: 端末入力処理の宣言
作成者: パスコー・セオ・ジェームズ
*/

#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

void handleInput(char *buffer, int maxLength, char *history[], int *historyCount);
void redrawLine(const char *terminalPrompt, const char *inputBuffer, int cursorPosition);

#endif // INPUT_HANDLER_H