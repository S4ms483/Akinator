#ifndef STR_H_
#define STR_H_

#include <stdio.h>

const size_t answerLen = 3;
const size_t nameLen = 50;
const int space = 32;
const int enter = 10;
const int tab = 9;
const int leftBracket = 40;


enum Answer
{
    Error, 
    Yes,
    No
};

typedef Answer Answer;

Answer DefineAnswer();
char* GetStdinStr();
char* GetBufferStr(char** pointer);

char* StrChr(char* str, int c);
int Strcmp(const char* str1, const char* str2);

bool IsSpace(char c);
bool IsBracket(char c);
void SkipSpaces(char** position);

#endif //STR_H_