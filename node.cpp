#include "node.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "str.h"

Node* NodeInit (char* name)
{
    assert(name != NULL);

    Node* node = (Node*)calloc(1, sizeof(Node));
    assert(node != NULL);

    char* nameArray = name;

    node->name = nameArray;
    node->left = NULL;
    node->right = NULL;
    node->parent = NULL; 

    // fprintf(stderr, "name = %s, left = %p, right = %p\n", node->name, node->left, node->right);

    return node;
}


void AddObj (Node** obj, char* name, char* question)
{
    assert(*obj != NULL);
    assert(name != NULL);
    assert(question != NULL);

    ReplaceWQuestion(question, obj);

    (*obj)->right = NodeInit(name);

    ((*obj)->right)->parent = *obj;

    fprintf(stderr, "obj = %s, obj->right = %s, obj->right->parent = %s\n", (*obj)->name, ((*obj)->right)->name, (((*obj)->right)->parent)->name);

}


void ReplaceWQuestion(char* question, Node** obj)
{
    assert(question != NULL);
    assert(*obj != NULL);

    fprintf(stderr, "Question = %s, obj = %p\n", question, *obj);

    Node* newLeft = *obj;
    Node* parent = (*obj)->parent;

    // fprintf(stderr, "Obj = %p\n", *obj);
    // fprintf(stderr, "parent = %p\n", parent);
    // fprintf(stderr, "parent->left = %p\n", parent->left);
    // fprintf(stderr, "parent->right = %p\n", parent->right);

    *obj = NodeInit(question);

    // fprintf(stderr, "NewLeft = %p\n", newLeft);
    // fprintf(stderr, "newObj = %p\n", *obj);

    if (parent != NULL)
    {
        if (parent->left == newLeft)
        {
            parent->left = *obj;
            fprintf(stderr, "parent = %s, obj = %s\n", parent->name, (*obj)->name);
        }

        if (parent->right == newLeft)
        {
            parent->right = *obj;
            fprintf(stderr, "parent = %s, obj = %s\n", parent->name, (*obj)->name);
        }

        (*obj)->parent = parent;
    }
    
    (*obj)->left = newLeft;
    newLeft->parent = *obj;
    fprintf(stderr, "obj = %s, newLeft = %s, newLeft->parent = %s\n", (*obj)->name, newLeft->name, (newLeft->parent)->name);

    // fprintf(stderr, "Obj before returning = %p\n", *obj);
}


bool IsQuestion(Node* node)
{
    assert(node != NULL);

    if ((node->left == NULL) && (node->right == NULL))
    {
        return false;
    }

    return true;
}


void NodeGuess(Node* root, Node** result)
{
    assert(root != NULL);

    while (IsQuestion(*result))
    {
        assert(*result != NULL);

        printf("%s? (y/n)\n", (*result)->name);

        Answer ans = DefineAnswer();

        switch (ans)
        {
            case Yes:
                *result = ((*result)->left);
                continue;
            
            case No:
                *result = ((*result)->right);
                continue;
            
            default:
                break;
        }
    }
    fprintf(stderr, "currnode = %s\n", (*result)->name);
}


void NodeDestroy(Node** node)
{
    assert(node != NULL);
    fprintf(stderr, "%s\n", (*node)->name);
    // fprintf(stderr, "node->left = %s, node->right = %s\n", ((*node)->left)->name, ((*node)->right)->name);
    
    if ((*node)->left != NULL)
    {
        NodeDestroy(&((*node)->left));
    }
    
    if ((*node)->right != NULL)
    {
        NodeDestroy(&((*node)->right));
    }

    free((*node)->name);
    free(*node);
    *node = NULL;
}