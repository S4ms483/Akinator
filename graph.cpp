#include "graph.h"

#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

#include "node.h"

void VisualDump(Node* root, int nDump)
{
    assert(root != NULL);

    char graph[50] = {0};

    sprintf(graph, "log/graph%d.txt", nDump); 

    // fprintf(stderr, "graph = %s\n", graph);

    FILE* graphFile = fopen(graph, "w");
    assert(graphFile != NULL);

    fprintf(graphFile, "digraph G\n \t{\n\t\trankdir = TB;\n\t\t node [shape = record];\n");

    PrintNode(root, graphFile);

    fprintf(graphFile, "}");

    fclose(graphFile);

    char comm [commLen] = {0};
    sprintf(comm, textComm, nDump, nDump);
    system(comm);
};


void PrintNode(Node* node, FILE* file)
{
    assert(node != NULL);
    assert(file != NULL);

    static int nElem = 0;
    int parent = nElem;

    fprintf(file, "\t\t%d [label = \" { %p | %s | parent = %p | { left = %p | right = %p } }\"]; \n", 
            nElem, node, node->name, node->parent, node->left, node->right);

    if (node->left)
    {
        nElem++;
        fprintf(file, "\t\t%d -> %d; \n", parent, nElem);
        PrintNode(node->left, file);
    }

    if(node->right)
    {
        nElem++;
        fprintf(file, "\t\t%d -> %d; \n", parent, nElem);
        PrintNode(node->right, file);
    }
}