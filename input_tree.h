#include <stdio.h>
#include <assert.h>
#include <cstring>

#ifndef FOR_INCLUDE
#include "types.h"
#endif
#ifndef FOR_CONST 
#include "const.h"
#endif

node_t* ReadNode(int* pos, char* buffer);
void DefineTypeAndValueOfNode(int* pos, char* buffer, node_t* node);
char* PutTreeFromFileToBuffer(int size);
int GetSizeOfInputFile(const char* file_name);
char* PutTreeFromFileToBuffer(int size);
