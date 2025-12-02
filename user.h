#ifndef USER_H_
#define USER_H_

#include <stdio.h>

#include "node.h"

typedef enum
{
    Guess,
    Def,
    Com,
    Exit,
    Err,
} Mode;


typedef struct
{
    Mode numMode;
    const char* strMode;
} Mode_t;

const Mode_t ModesArray[5] = {
    {Guess, "g"},
    {Def, "d"},
    {Com, "c"},
    {Exit, "e"},
    {Err, "?"}
};

const int nMode = 4;
static const char* TxtFile = "akinator.txt";

Node* Output();
char* AskMode();
Mode StrToMode(char* modeStr);
void GuessM(Tree* tree);
char* CreateNewBase(Tree* tree);
void CreateNewNode(Node** result);
void Define(Tree* tree);
void DefOutput(Node* node);
void Compare(Tree* tree);
void ComOutput(Node* node1, Node* node2);

#endif //USER_H_