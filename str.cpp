#include "str.h"

#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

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


char* GetStdinStr()
{
    char* name = (char*)calloc(nameLen, sizeof(char));
    assert(name != NULL);

    size_t i = 0;
    size_t nameSize = nameLen;

    int currLetter = getchar();
    // fprintf(stderr, "currLetter = %c\n", currLetter);

    while ((currLetter != 0) && (currLetter !='\n'))
    {
        if (i > nameLen - 2)
        {
            name = (char*)realloc(name, nameSize + nameLen);
            assert(name != NULL);
        }

        name[i] = (char)currLetter;
        i++;

        fflush(stdin);

        currLetter = getchar();
    }

    fflush(stdin);

    return(name);
}


char* GetBufferStr(char** pointer)
{
    char* name = (char*)calloc(nameLen, sizeof(char));
    assert(name != NULL);

    size_t i = 0;
    size_t nameSize = nameLen;

    int currLetter = (int)**pointer;
    (*pointer)++;


    while ((currLetter != 0) && (currLetter !='\"'))
    {
        if (i > nameLen - 2)
        {
            name = (char*)realloc(name, nameSize + nameLen);
            assert(name != NULL);
        }

        name[i] = (char)currLetter;
        i++;

        currLetter = (int)**pointer;
        (*pointer)++;
    }

    return(name);
}


char* StrChr(char* str, int c)
{

    while (*str != '\0')
    {
        if (*str == c) 
        {
            return str;
        }
        ++str;
    }

    if (c == '\0')          
    {
        return str;
    }

    return NULL;
}


int Strcmp(const char* str1, const char* str2)
{
    int i = 0;

    while ((str1[i] == str2[i] && str1[i] != '\0'))
    {
        i++;
    }

    if (str1[i] == '\0' && str2[i] == '\0')
    {
        return 0;
    }

    return (str1[i] > str2[i]) ? 1 : -1;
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