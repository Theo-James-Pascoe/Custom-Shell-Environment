/*
main.c
目的: シェルプログラムの main 関数
作成者: パスコー・セオ・ジェームズ & エリック・グジェスコフ
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <termios.h>
#include "token.h"
#include "command.h"
#include "commandLineProcessor.h"
#include "inputHandler.h"
#include "bangOperatorSubstitution.h"
#include "wildcard.h"
#include "commandLineConstants.h"
#include "terminalStateHandler.h"
#include <unistd.h>
#include <signal.h>
#include "pipes.h"
#include "signalHandling.h"

const char* HISTORY_FILENAME = "shellCommandHistory.txt";

int loadCommandHistory(char* commandHistory[])
{
  char commandBuffer[MAX_LINE_LENGTH];
  int loadedCommandCount = 0;
  FILE* filePointer = fopen(HISTORY_FILENAME, "r");

  // 履歴ファイルが開けない場合は読み込み件数 0 を返す
  if (!filePointer)
  {
    return 0;
  }

  while (fgets(commandBuffer, sizeof(commandBuffer), filePointer) && loadedCommandCount < MAXIMUM_NUMBER_OF_COMMANDS)
  {
    // 改行文字を除去する
    commandBuffer[strcspn(commandBuffer, "\n")] = 0;
    // コマンド文字列を複製する（strdup のため後で free が必要）
    commandHistory[loadedCommandCount++] = strdup(commandBuffer);
  }

  fclose(filePointer);

  return loadedCommandCount;
}

void addCommandToHistory(char* commandInputText, char* commandHistory[], int* historyCount)
{
  FILE* filePointer;

  if (*historyCount >= MAXIMUM_NUMBER_OF_COMMANDS)
  {
    free(commandHistory[0]);
    memmove(&commandHistory[0], &commandHistory[1], sizeof(char*) * (MAXIMUM_NUMBER_OF_COMMANDS -1));
    // 先頭を削除した直後はまだ追加していないため、履歴件数を 1 減らす
    (*historyCount)--;
  }

  // 入力文字列を履歴配列の末尾に追加し、件数を増やす
  commandHistory[*historyCount] = strdup(commandInputText);
  (*historyCount)++;

  filePointer = fopen(HISTORY_FILENAME, "a");

  if (filePointer)
  {
    fprintf(filePointer, "%s\n", commandInputText);
    fclose(filePointer);
  }
}

int getTerminalFileDescriptor() {
  char name[L_ctermid];
  // 端末デバイス名を取得する（例: /dev/tty）
  char * shellPath = ctermid(name);
  printf("Shell path is: %s\n", shellPath);
  if (shellPath == NULL) {
    perror("unable to get shell path\n");
    exit(-2);
  }
  int terminalFileDescriptor = open(shellPath, O_RDWR);

  // open 失敗時は -1
  return terminalFileDescriptor;
}

int main() {
  ignoreCtrlCandZandBackwardsSlashSignals();
  int shellFileDescriptor = getTerminalFileDescriptor();
  setupChildTerminationSignalHandler();
  setupSignalDebugger(); // シグナルデバッガを初期化する

  if (shellFileDescriptor < 0) {
    perror("Unable to obtain current shells file descriptor\n");
    exit(-1);
  }

  printf("Shell file descriptor: %i\n", shellFileDescriptor);

  char *token[MAX_NUM_TOKENS + 2]; // 末尾の ";" 用と NULL 終端用に +2（token 化のみなら +1 で足りる）
  int tokenAmount = 0;
  char inputLine[MAX_LINE_LENGTH];
  Command command[MAXIMUM_NUMBER_OF_COMMANDS];
  int commandAmount = 0;
  char* terminalPrompt;
  char* commandHistory[MAXIMUM_NUMBER_OF_COMMANDS];
  int commandHistoryCount = 0;

  memset(command, 0, sizeof(command)); // コマンド配列を初期化する

  // シェルを独自のプロセスグループに入れる
  // シェルのプロセスグループ ID を取得する
  pid_t shellPgid = getpgrp();
  // シェルの pid を pgid に設定する
  setpgid(0, shellPgid);   // pid == pgid => プロセスはプロセスグループリーダー

  // シェルをフォアグラウンドプロセスグループに入れる
  tcsetpgrp(shellFileDescriptor, shellPgid); // 自動のはずだが、念のための予防措置

  commandHistoryCount = loadCommandHistory(commandHistory);

  setenv("TERMINALPROMPT", "$ ", 1);

  enableRawMode(); // 矢印キー入力を正しく扱うため raw 入力モードを有効化する

  while (1)
  {
      // SIGCHLD を受け取ったが、まだフォアグラウンド子の wait 中ではない
      if (getSigchildCaptured() == 1) { // 例: パイプの左側プロセス
        claimChildren(); // 終了した子プロセスを wait で回収する
      }
    // プロンプト表示・入力前に、シェルが端末のフォアグラウンドであることを確認する
    if(tcgetpgrp(STDIN_FILENO) == getpgrp()) {
      // まず端末プロンプトを出力する
      terminalPrompt = getenv("TERMINALPROMPT");
      printf("%s ", terminalPrompt);
      fflush(stdout);

      handleInput(inputLine, MAX_LINE_LENGTH, commandHistory, &commandHistoryCount);

      if (inputLine[strlen(inputLine)-1] == '\n')
      {
        inputLine[strlen(inputLine)-1] = '\0';
      }

      // 入力が空ならループを再開する
      if (strlen(inputLine) == 0)
      {
        continue;
      }

      char historySubstitutedInput[MAX_LINE_LENGTH];
      int bangSubstitutionStatus = substituteBangOperators(inputLine, historySubstitutedInput, commandHistory, commandHistoryCount);

      if (bangSubstitutionStatus == BANG_SUCCESS)
      {
        strncpy(inputLine, historySubstitutedInput, sizeof(inputLine) -1);
        inputLine[sizeof(inputLine) - 1] = '\0';
      }
      else if (bangSubstitutionStatus == BANG_ERROR) // 置換が無効な場合は入力を無視する
      {
        continue;
      }

      addCommandToHistory(inputLine, commandHistory, &commandHistoryCount);

      tokenAmount = tokenise(inputLine, token);
      if (tokenAmount == 0) {
        fprintf(stderr, "0 tokens detected, please use the following input format: 'command -argument1 -argument2 | command & command ; command -argument1\n");
        continue;
      } else if (tokenAmount == -1) {
        fprintf(stderr, "0 tokens detected, please use the following input format: 'command -argument1 -argument2 | command & command ; command -argument1\n");
        continue;
      }

      substituteWildcards(token, &tokenAmount);
      commandAmount = separateCommands(token, command);
      
      // 分割された各コマンドについて
      for(int i = 0; i < commandAmount; i++)
      {
        // 現在のコマンドを処理する

        // リダイレクション情報のログ出力
        if (command[i].stdin_file != NULL)
        {
          printf("Stdin was received from %s\n", command[i].stdin_file);
        }
        if (command[i].stdout_file != NULL)
        {
          printf("Stdout was redirected to %s\n", command[i].stdout_file);
        }
        if (isCommandSeperatorPipeSymbol(&(command[i]))) { // 現在のコマンドが次のコマンドと | で区切られている
          int pipeFileDescriptor[2];
          if (pipe(pipeFileDescriptor) != 0) { // パイプ作成エラー
            perror("Failed to create pipe\n");
            return -5;
          }
          command[i].pipeWriteFileDescriptor = pipeFileDescriptor[1]; // 左側コマンドがパイプの書き込み fd を保持
           if (command[i].pipeWriteFileDescriptor != -1)
          {
            printf("Pipe write file descriptor was redirected to %i\n", command[i].pipeWriteFileDescriptor);
          }
          command[i+1].pipeReadFileDescriptor = pipeFileDescriptor[0]; // 右側コマンドがパイプの読み取り fd を保持
           if (command[i].pipeReadFileDescriptor != -1)
          {
           printf("Pipe read file descriptor was redirected to %i\n", command[i].pipeReadFileDescriptor);
          }
        }

        processCommand(&command[i], shellFileDescriptor, shellPgid);
        
        tcsetpgrp(shellFileDescriptor, shellPgid);
        free(command[i].argv);
        enableRawMode();
      }
    }
  }

  
  for (int i = 0; i < commandHistoryCount; i++)
  {
    free(commandHistory[i]);
  }

  exit(0);
}