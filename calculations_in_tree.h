#ifndef FOR_INCLUDE
#include "types.h"
#endif
#ifndef FOR_CONST
#include "const.h"
#endif

#include "dump_tree.h" 

#define d DerivativeForTask
#define c MakeCopyOfBranch
#define LEFT_NUM ((node->left)->value).op_num
#define RIGHT_NUM ((node->right)->value).op_num
#define LEFT_TYPE (node->left)->type
#define RIGHT_TYPE (node->right)->type

node_t* DerivativeOfNum(node_t* node);
node_t* DerivativeOfVar(node_t* node);
node_t* DerivativeForTask(node_t* node); 
node_t* DerivativeOfMul(node_t* node);
node_t* DerivativeOfSin(node_t* node);
node_t* DerivativeOfCos(node_t* node);
node_t* MakeCopyOfBranch(node_t* node);
node_t* NewNode(typee type, char* operation, node_t* left_node, node_t* right_node);
node_t* DerivativeOfDeg(node_t* node);
node_t* ConstantOptimization(node_t* node, FILE* filee);
node_t* BodyOfConstantOptimisation(node_t* node, FILE* filee);
void FindAmountOfNodes(int* amount, node_t* node);
double AddNum(double num1, double num2);
double MulNum(double num1, double num2);
double SubNum(double num1, double num2);
double DivNum(double num1, double num2);
double DegNum(double num1, double num2);
