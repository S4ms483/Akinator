#include "dump.h"

#include <stdio.h>
#include <assert.h>

#include "graph.h"

void TreeDump(Node* root)
{
    static int nDump = 0;
    
    nDump ++;

    FILE* logFile = fopen(LogF, "a");
    assert(logFile != NULL);

    VisualDump(root, nDump);

    fprintf(logFile, "<!DOCTYPE html>\n<html>\n<body>\n<pre>");
    
    fprintf(logFile, "<h3> <font color = red> --------------Dump number %d -------------</font> </h3>\n", nDump);

    fprintf(logFile, "Root address = %p\n", root);

    fprintf(logFile, "Image:\n");
    fprintf(logFile, "<img src=dump%d.png width = 500px>\n", nDump);


    fprintf(logFile, "--------------------------------------------------");

    fclose(logFile);
}