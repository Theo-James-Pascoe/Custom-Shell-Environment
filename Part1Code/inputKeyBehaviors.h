/*
inputKeyBehaviors.h
目的: 個別入力動作の宣言
作成者: パスコー・セオ・ジェームズ
*/

#ifndef INPUT_KEY_BEHAVIORS_H
#define INPUT_KEY_BEHAVIORS_H

void upArrowBehavior(char* inputBuffer, char* commandHistory[], int* historyCount, int* historyIndex, 
    int* cursorPosition, int maxLength, const char* terminalPrompt);
void downArrowBehavior(char* inputBuffer, char* commandHistory[], int* historyCount, int* historyIndex,
int* cursorPosition, int maxLength, const char* terminalPrompt);
void rightArrowBehavior(char* inputBuffer, int* cursorPosition);
void leftArrowBehavior(int* cursorPosition);
void backspaceBehavior(char* inputBuffer, int* cursorPosition, const char* terminalPrompt);
void printableCharacterBehavior(char inputCharacter, char* inputBuffer, int* cursorPosition, int maxLength, const char* terminalPrompt);

#endif // INPUT_KEY_BEHAVIORS_H