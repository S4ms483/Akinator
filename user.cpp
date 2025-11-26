#include "user.h"

#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

#include "node.h"
#include "str.h"
#include "file.h"

Node* Output()
{
    Node* root = NULL;

    printf("Do you want me to guess someone? (y/n)\n");

    bool continueFlag = true;

    while (continueFlag)
    {
        Answer ans = DefineAnswer();

        if (ans != Yes)
        {
            break;
        }

        printf("Do you want to create a new base (otherwise an existing one will be used)? (y/n)\n");
        ans = DefineAnswer();

        if (ans == Yes)
        {
            system("rm akinator.txt");
            system("touch akinator.txt");
            char* rootName = (char*)calloc(2, sizeof(char));
            rootName[0] = '?';

            root = NodeInit(rootName);
        }

        else
        {
            root = FileInput(TxtFile);
        }

        Node** result = &(root);
        
        NodeGuess(root, result);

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
                printf("Who is it then?\n");
                fflush(stdout);
                int c = getchar();
                char* newName = GetStdinStr();
                fflush(stdout);
                assert(newName != NULL);

                printf("what distincts %s from %s?\n", (*result)->name, newName);
                char* question = GetStdinStr();
                fprintf(stderr, "question = %s\n", question);
                fflush(stdout);
                assert(question != NULL);

                AddObj(result, newName, question);

                fprintf(stderr, "root = %s\n", root->name);

                break;
            }

            default:
            {
                break;
            }
        }

        printf("Do you want to continue?\n");

        ans = DefineAnswer();

        continueFlag = (ans == Yes);

    }
    return root;

    fprintf(stderr, "root = %s\n", root->name);
}