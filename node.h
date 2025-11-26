#ifndef NODE_H_
#define NODE_H_

#include <stdio.h>

enum NodeErr
{
    NoError,
    WrongAddress,
};

struct Node
{
    char* name;
    Node* left;
    Node* right;
    Node* parent;
};

typedef Node Node;

// const size_t nameLen = 100;

Node* NodeInit(char* name);
void AddObj (Node** obj, char* name, char* question);
void ReplaceWQuestion(char* question, Node** obj);
bool IsQuestion(Node* node);
void NodeGuess(Node* root, Node** result);
void NodeDestroy(Node** node);

#endif //NODE_H_