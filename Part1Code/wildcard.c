/*
wildcard.c
目的: コマンドトークンのワイルドカード展開の実装
作成者: パスコー・セオ・ジェームズ
*/

#include <stdio.h>
#include <string.h>
#include <glob.h>
#include <stdlib.h>

#include "wildcard.h"
#include "commandLineConstants.h"

/*
目的:
    コマンドのトークンを走査し、見つかったワイルドカードを
    glob() によるファイル名に置き換える。
パラメータ:
    tokens: 現在のトークン配列
    tokenCount: 現在格納されているトークン数へのポインタ
*/
void substituteWildcards(char **tokens, int *tokenCount)
{
    // 展開結果を一時配列に溜めてから tokens に反映する
    char *substitutionResults[MAX_NUM_TOKENS];
    int substitutedCount = 0; // これまでに追加されたトークン数
    glob_t matchedFiles; // glob による一致ファイル検索の結果

    for (int i = 0; i < *tokenCount; i++) // コマンドラインの各トークンを走査する
    {
        if (strchr(tokens[i], '*') || strchr(tokens[i], '?')) // トークンにワイルドカードが含まれる場合
        {
            // glob が一致ファイルを見つけた場合、すべて複製して格納し、glob のメモリを解放する
            if (glob(tokens[i], 0, NULL, &matchedFiles) == 0)
            {    
                for (size_t j = 0; j < matchedFiles.gl_pathc; j++)
                {
                    substitutionResults[substitutedCount++] = strdup(matchedFiles.gl_pathv[j]);
                }

                globfree(&matchedFiles);
            } 
            else // glob が一致ファイルを見つけられない場合、元のトークンをそのまま保持する
            {
                substitutionResults[substitutedCount++] = strdup(tokens[i]);
            }
        } 
        else // トークンにワイルドカードが含まれない場合、そのまま置換結果にコピーする
        {
            substitutionResults[substitutedCount++] = strdup(tokens[i]);
        }
    }

    // 元のトークンリストを置換結果で置き換える
    for (int i = 0; i < substitutedCount; i++)
    {
        tokens[i] = substitutionResults[i];
    }

    // トークン配列の末尾に NULL を置く
    tokens[substitutedCount] = NULL; 

    // トークン数を新しいトークン数に合わせて更新する
    *tokenCount = substitutedCount; 
}