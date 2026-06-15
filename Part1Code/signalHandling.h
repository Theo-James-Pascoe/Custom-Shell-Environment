/*
signalHandling.h
目的: シグナル処理の宣言
作成者: エリック・グジェスコフ
*/

#ifndef SIGNALHANDLING_H
#define SIGNALHANDLING_H
#include <signal.h>

sig_atomic_t getSigchildCaptured();

void printSignal(int signalNumber);

void setupSignalDebugger();

void claimChildren();

void captureSigChild();

void setupChildTerminationSignalHandler();

void ignoreCtrlCandZandBackwardsSlashSignals();

#endif