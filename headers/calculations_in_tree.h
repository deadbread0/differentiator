#ifndef FOR_INCLUDE
#include "types.h"
#endif
#define d DerivativeForTask
#define c MakeCopyOfBranch

node_t* DerivativeOfNum(node_t* node);
node_t* DerivativeOfVar(node_t* node);
node_t* DerivativeForTask(node_t* node); 
node_t* DerivativeOfMul(node_t* node);
node_t* MakeCopyOfBranch(node_t* node);
node_t* NewNode(typee type, char* operation, node_t* left_node, node_t* right_node);
node_t* DerivativeOfDeg(node_t* node);
