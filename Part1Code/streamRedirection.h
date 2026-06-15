/*
streamRedirection.h
目的: ストリームリダイレクションの宣言
作成者: パスコー・セオ・ジェームズ & エリック・グジェスコフ
*/

#ifndef STREAMREDIRECTION_H
#define STREAMREDIRECTION_H

void redirectStreams(char targetStdin[], char targetStdout[], char targetStderr[], int * originalStdin, int * originalStdout, int * originalStderr, int * redirectedStdinFileDescriptor, int * redirectedStdoutFileDescriptor, int * redirectedStderrFileDescriptor);
void restoreStreams(int * originalStdin, int * originalStdout, int * originalStderr, int * redirectedStdinFileDescriptor, int * redirectedStdoutFileDescriptor, int * redirectedStderrFileDescriptor);

void detectStdinRedirection(char targetStdin[],  int* originalStdin, int * redirectedStdinFileDescriptor);
void detectStdoutRedirection(char targetStdout[], int* originalStdout, int * redirectedStdoutFileDescriptor);
void detectStderrRedirection( char targetStderr[], int * originalStderr, int * redirectedStderrFileDescriptor);

void restoreStdinStream(int* originalStdin, int * redirectedStdinFileDescriptor);
void restoreStdoutStream(int* originalStdout, int * redirectedStdoutFileDescriptor);
void restoreStderrStream(int * originalStderr, int * redirectedStderrFileDescriptor);

int redirectStdin(char* newStdin, int * originalStdin);
int redirectStdout(char* newStdout, int * originalStdout);
int redirectStderr(char* newStderr, int * originalStderr);

#endif