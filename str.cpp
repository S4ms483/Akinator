#include "str.h"

#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

Answer DefineAnswer()
{
    char answer[answerLen] = {0};
    
    scanf("%2s", answer);
    answer[2] = 0;

    fflush(stdin);

    if ((answer[1] == 0) && (answer[0] == 'y'))
    {
        return Yes;
    }

    if ((answer[1] == 0) && (answer[0] == 'n'))
    {
        return No;
    }

    printf("Unknown command :/\n");
    return Error;
}


char* GetStr(FILE* inputFile)
{
    char* str = NULL;
    size_t strLen = 0;

    int read = getline(&str, &strLen, inputFile);
    assert(read != -1);

    return str;
}


bool IsSpace(char c)
{
    return ((int(c) == space) || (int(c) == enter) || (int(c) == tab));
}


bool IsBracket(char c)
{
    return (int(c) == leftBracket);
}


void SkipSpaces(char** position)
{
    while (IsSpace(**position))
    {
        (*position)++;
    }
}