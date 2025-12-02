#include <stdio.h>

#include "node.h"
#include "dump.h"
#include "user.h"
#include "file.h"

int main()
{
    char* modeStr = AskMode();
    Mode gameMode = StrToMode(modeStr);

    fprintf(stderr, "mode = %d\n", gameMode);

    Node* root = NodeInit("?");
    Tree* tree = TreeInit(root);

    while(gameMode != Exit)
    {
        switch (gameMode)
        {
            case (Guess):
                GuessM(tree);
                break;
            
            case (Def):
                Define(tree);
                break;

            case (Com):
                Compare(tree);
                break;

            case(Err):
                break;
        }
    }

    TreeDump(tree->root);

    FileOutput(tree->root, TxtFile);
    fprintf(stderr, "root = %s\n", (tree->root)->name);

    NodeDestroy(&(tree->root));
    // TreeDestroy(tree);
}