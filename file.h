#ifndef FILE_H_
#define FILE_H_

#include <stdio.h>

#include "node.h"


void FileOutput(Node* root, const char* file);
void NodeOutput(Node* node, FILE* file, size_t rank);

Node* FileInput(const char* file);
Node* NodeInput(char** pointer, Node* parent);

char* CreateBuffer(size_t* buffersize, const char* file);

#endif //FILE_H_