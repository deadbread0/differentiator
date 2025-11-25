#include <stdio.h>
#include <assert.h>
#include <cstring>

#ifndef FOR_INCLUDE
#include "types.h"
#endif

#include <sys/types.h>
#include <sys/stat.h>

node_t* ReadNode(int* pos, char* buffer);
void DefineTypeAndValueOfNode(int* pos, char* buffer, node_t* node);
char* PutTreeFromFileToBuffer(int size);
int GetSizeOfInputFile(const char* file_name);
char* PutTreeFromFileToBuffer(int size);
