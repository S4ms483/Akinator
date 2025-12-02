#include <stdio.h>

#include "node.h"

static const char* textComm = "dot log/graph%d.txt -T png -o log/dump%d.png";
static const size_t commLen = 50;

void VisualDump(Node* root, int nDump);
void PrintNode(Node* node, FILE* file);