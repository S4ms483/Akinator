#include "user.h"

#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "node.h"
#include "str.h"
#include "file.h"


char* AskMode()
{
    printf("What do you want me to do?\n");
    printf("<g> - guess someone\n");
    printf("<d> - give an object definition\n");
    printf("<c> - compare two objects\n");
    printf("<e> - exit\n");

    char* mode = GetStr(stdin);
    assert(mode != NULL);

    // fprintf(stderr, "%s\n", mode);

    return(mode);
}


Mode StrToMode(char* modeStr)
{
    assert(modeStr != NULL);

    int i = 0;
    while ((strcmp(modeStr, ModesArray[i].strMode) == 0) && (i < nMode))
    {
        i++;
    }

    return ModesArray[i].numMode;
}


void GuessM(Tree* tree)
{
    printf("Do you want to create a new base (otherwise an existing one will be used)? (y/n)\n");
    Answer ans = DefineAnswer();
    Node* root = NULL;

    if (ans == Yes)
    {
        char* rootName = CreateNewBase(tree);
        root = NodeInit(rootName);
    }

    else 
    { 
        root = FileInput(TxtFile); 
        tree->treeFile = TxtFile;
    }

    tree->root = root;

    Node** result = &(root);
    NodeGuess(result);
    printf("Is %s what you thought of?\n", (*result)->name);

    ans = DefineAnswer();
    switch (ans)
    {
        case Yes:
        {
            printf("I won :)\n");
            break;
        }

        case No:
        {
            CreateNewNode(result);
            break;
        }

        default:
        {
            break;
        }
    }
}


char* CreateNewBase(Tree* tree)
{
    printf("Enter name of the file for a new base\n");
    fflush(stdout);

    char* ans = NULL;
    size_t ansLen = 0;
    int read = getline(&ans, &ansLen, stdin);
    assert(read > 0);

    remove(TxtFile);

    tree->treeFile = ans;

    char* rootName = (char*)calloc(2, sizeof(char));
    assert(rootName != NULL);

    rootName[0] = '?';

    return rootName;
}


void CreateNewNode(Node** result)
{
    printf("Who is it then?\n");
    fflush(stdout);
    char* newName = GetStr(stdin);
    assert(newName != NULL);

    printf("what distincts %s from %s?\n", (*result)->name, newName);
    char* question = GetStr(stdin);
    assert(question != NULL);

    AddObj(result, newName, question);
}


void Define(Tree* tree)
{
    if (tree == NULL)
    {
        Node* root = FileInput(TxtFile);
        tree->treeFile = TxtFile;
        tree->root = root;
    }

    printf("who do you want me to define?\n");
    char* name = GetStr(stdin);

    Node* ans = FindNode(tree->root, name);

    if (ans == NULL) { printf("there's no such object:/\n"); }

    else { DefOutput(ans); }
}


void DefOutput(Node* node)
{
    char** def = NULL;
    char* beg = NULL;

    int defLen = NodeDef(node, def, beg);
    printf("%s definition:\n", node->name);

    for (int i = defLen - 1; i >= 0; i--)
    {
        if (beg[defLen] == 0) { printf ("not "); }
        printf("%s\n", def[i]);
    }

    free(def);
    free(beg);
}


void Compare(Tree* tree)
{
    if (tree == NULL)
    {
        Node* root = FileInput(TxtFile);
        tree->treeFile = TxtFile;
        tree->root = root;
    }

    printf("Enter objects to compare on separate lines\n");

    char* name1 = GetStr(stdin);
    char* name2 = GetStr(stdin);

    Node* node1 = FindNode(tree->root, name1);
    Node* node2 = FindNode(tree->root, name2);

    if ((node1 == NULL) || (node2 == NULL)) 
    { 
        printf("One of the objects doesn't exist in the base\n"); 
    }

    else { ComOutput(node1, node2); }
}


void ComOutput(Node* node1, Node* node2)
{
    char** def1 = NULL;
    char** def2 = NULL;
    char* beg1 = NULL;
    char* beg2 = NULL;

    size_t def1Len = NodeDef(node1, def1, beg1);
    size_t def2Len = NodeDef(node2, def2, beg2);

    while ((def1Len != 0) && (def2Len != 0))
    {
        printf("Common:\n");
        while((strcmp(def1[def1Len], def2[def2Len]) == 0) && (beg1[def1Len] == beg2[def2Len]))
        {
            if (beg1[def1Len] == 0) { printf ("not "); }
            printf("%s\n", def1[def1Len]);
            def1Len--;
            def2Len--;
        }
    }

    printf("Differences:\n");
    printf("%s:\n", node1->name);
    while (def1Len != 0)
    {
        if (beg1[def1Len] == 0) { printf ("not "); }
        printf("%s\n", def1[def1Len]);
        def1Len--;
    }

    printf("%s:\n", node2->name);
    while (def2Len != 0)
    {
        if (beg2[def2Len] == 0) { printf ("not "); }
        printf("%s\n", def2[def2Len]);
        def2Len--;
    }
}