/*
token.c
目的: 入力行をトークンの配列に分割する
作成者: エリック・グジェスコフ
*/

#include <string.h>
#include "token.h"
#include "commandLineConstants.h"


int tokenise (char *inputLine, char *token[]) {
  int index = 0;
  int count = 0;

  char * singleToken = strtok(inputLine, " \n\t\r");
  // 最初のインデックスにトークンまたは NULL を書き込む
  if(singleToken == NULL) {
        // 空白のみまたは空入力の場合、0 を返す
    token[count] = NULL; // 配列末尾を NULL で終端する
    return count;
  }

  token[index] = singleToken;
  count++;

  // strtok が NULL 以外のポインタを返す間、ループを続ける
  while ((singleToken = strtok(NULL, " \n\t\r")) != NULL) {
    index++;

    if (count == MAX_NUM_TOKENS) {
      token[count] = NULL; // 配列末尾を NULL で終端する
      return -1;
    }

    token[index] = singleToken;
    count++;
  }

  // token のサイズは MAX_NUM_TOKENS + 2 なので、末尾に常に NULL ポインタを追加できる
  token[count] = NULL; // 配列末尾を NULL で終端する

  return count;
}
