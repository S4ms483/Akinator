#include "file.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#include "node.h"
#include "str.h"
#include "dump.h"

void FileOutput(Node* root, const char* file)
{
    assert(root != NULL);
    assert(file != NULL);

    FILE* wFile = fopen(file, "r+");
    assert(wFile != NULL);

    size_t rank = 0;

    NodeOutput(root, wFile, rank);
}


void NodeOutput(Node* node, FILE* file, size_t rank)
{
    assert(node != NULL);
    assert(file != NULL);
    
    fprintf(file, "( \"%s\" ", node->name);
    
    if (!IsQuestion(node))
    {
        fprintf(file, "nil nil )");
        return;
    }
    
    NodeOutput(node->left, file, rank);
    rank++;
    
    fprintf(file, "\n");
    for (size_t i = 0; i < rank; i++)
    {
        fprintf(file, "\t");
    }
    NodeOutput(node->right, file, rank);

    fprintf(file, ")");
}


char* CreateBuffer(size_t* buffersize, const char* file)
{
    assert(buffersize != NULL);
    assert(file != NULL);

    FILE* fp = fopen(file, "r+");
    assert(fp != NULL);

    int descriptor = fileno(fp);
    assert(descriptor != -1);
    // fprintf(stderr, "Descriptor = %d\n", descriptor);

    struct stat statistics;
    fstat(descriptor, &statistics);
    assert(statistics.st_size != -1);
    // fprintf(stderr, "Statistics size = %ld\n", statistics.st_size);

    long int size = statistics.st_size;
    char* buffer = (char*)calloc((size_t)size + 1, sizeof(char));

    *buffersize = fread(buffer, sizeof(char), (size_t)size, fp);

    for (size_t i = 0; i < *buffersize; i++)
    {
        if (buffer[i] == '\n')
        {
            buffer[i] = ' ';
        }
    }

    // fprintf(stderr, "Buffer size in CreateBuffer = %lu, file = %s, size = %lu\n", *buffersize, file, size);

    fclose(fp);

    // fprintf(stderr, "--------Buffer---------");

    // for (size_t i = 0; i < *buffersize; i++)
    // {
    //     fprintf(stderr, "%c\n", buffer[i]);
    // }

    // fprintf(stderr, "------------------------");

    return buffer;
}


Node* FileInput(const char* file)
{
    assert(file != NULL);

    size_t buffersize = 0;
    char* buffer = CreateBuffer(&buffersize, file);

    // fprintf(stderr, "Buffersize = %lu\n", buffersize);

    char* currChr = buffer;
    Node* currParent = NULL;

    Node* root = NodeInput(&currChr, currParent);

    TreeDump(root);

    free(buffer);
    return root;
}


Node* NodeInput(char** pointer, Node* parent)
{
    // fprintf(stderr, "char = %c\n", **pointer);
    SkipSpaces(&(*pointer));
    
    if (IsBracket(**pointer))
    {
        *pointer = StrChr(*pointer, '\"') + 1;

        char* name = GetBufferStr(&(*pointer));
        (*pointer)++;

        Node* newNode = NodeInit(name);
        newNode->parent = parent;

        newNode->left = NodeInput(&(*pointer), newNode);
        newNode->right = NodeInput(&(*pointer), newNode);

        *pointer = StrChr(*pointer, ')') + 1;
        return newNode;
    }

    char child[4] = {0};

    int ret = sscanf(*pointer, "%3s", child);
    assert(ret > 0);

    if (Strcmp(child, "nil") == 0)
    {
        fprintf(stderr, "child = nil\n");
        *pointer = StrChr(*pointer, 'l') + 1;
        
        return NULL;
    }

    printf("Unknown command\n");
    return NULL;
}