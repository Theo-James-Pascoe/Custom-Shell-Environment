/*
signalHandling.c
目的: シェルにおけるシグナル処理の実装
作成者: エリック・グジェスコフ
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <errno.h>
#include "signalHandling.h"


sig_atomic_t sigchildCaptured = 0;

sig_atomic_t getSigchildCaptured() {
    return sigchildCaptured;
}

void printSignal(int signalNumber) {
  if (signalNumber == SIGTTOU) {
    printf("SIGTTOU received\n");
  }
  if (signalNumber == SIGTTIN) {
    printf("SIGTTIN received\n");
  }
  else if (signalNumber == SIGHUP) {
    printf("SIGHUP received\n");
  }
}

void setupSignalDebugger() {
  struct sigaction signalAction;
  signalAction.sa_handler = printSignal;

  sigset_t signalSet;
  sigemptyset(&signalSet); // シグナルをブロックしない
  signalAction.sa_mask = signalSet;

  signalAction.sa_flags = 0;

  if (sigaction(SIGTTOU, &signalAction, NULL) != 0) {
    perror("SIGTTOU error");
    exit(1);
  }
  if (sigaction(SIGTTIN,  &signalAction, NULL) != 0) {
    perror("sigaction SIGTTIN");
    exit(1);
  }
  if (sigaction(SIGHUP, &signalAction, NULL) != 0) {
    perror("sigaction SIGHUP");
    exit(1);
  }
}

// CTRL-C (SIGINT)、CTRL-\ (SIGQUIT)、CTRL-Z (SIGTSTP) を無視する
void ignoreCtrlCandZandBackwardsSlashSignals() {
  sigset_t signalSet;
  sigemptyset(&signalSet);
  sigaddset(&signalSet, SIGINT);
  sigaddset(&signalSet, SIGQUIT);
  sigaddset(&signalSet, SIGTSTP);

  sigprocmask(SIG_SETMASK, &signalSet, NULL);
}

void claimChildren() {
  pid_t childPid = 1;

  while(childPid > 0) {
    childPid = waitpid(-1, (int *)0, WNOHANG); // waitpid(-1, …, WNOHANG): 終了した子の pid を返す。戻り値 0 はまだ終了なし
    // 子プロセスが存在しなくなり waitpid が -1 を返すまで続け、ループを抜ける
  }
  sigchildCaptured = 0;
}

void captureSigChild() {
  sigchildCaptured = 1;
}

void setupChildTerminationSignalHandler() {
  struct sigaction action;
  //action.sa_handler = claimChildren;
  action.sa_handler = captureSigChild;
  sigemptyset(&action.sa_mask);
  action.sa_flags = SA_NOCLDSTOP; // 子プロセスが停止したときの通知を受け取らない
  sigaction(SIGCHLD, (struct sigaction *) & action, (struct sigaction *) 0);
}