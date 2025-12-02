#ifndef NODE_H_
#define NODE_H_

#include <stdio.h>

// enum NodeErr
// {
//     NoError,
//     WrongAddress,
// };

typedef struct Node
{
    char* name;
    Node* left;
    Node* right;
    Node* parent;
} Node;


typedef struct
{
    Node* root;
    const char* treeFile;
} Tree;


Node* NodeInit(char* name);
Tree* TreeInit(Node* root);
void AddObj (Node** obj, char* name, char* question);
void ReplaceWQuestion(char* question, Node** obj);
bool IsQuestion(Node* node);
void NodeGuess(Node** result);
Node* FindNode(Node* node, char* name);
int NodeDef(Node* node, char** def, char* beg);
void NodeDestroy(Node** node);
// void TreeDestroy(Tree* tree);

#endif //NODE_H_