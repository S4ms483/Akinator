#include <stdio.h>

#include "node.h"
#include "dump.h"
#include "user.h"
#include "file.h"

int main()
{
    // TreeDump(node3);

    // AddObj(node2, str4, str5);

    // TreeDump(node3);

    Node* root = Output();
    TreeDump(root);

    // const char* TxtFile = "akinator.txt";

    FileOutput(root, TxtFile);
    fprintf(stderr, "root = %s\n", root->name);

    // Node* root = FileInput(TxtFile);

    NodeDestroy(&root);
}