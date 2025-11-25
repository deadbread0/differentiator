#include "headers/calculations_in_tree.h"
#include "headers/tree_operations.h"
#include <cstdlib>
#include <cstring>

node_t* DerivativeOfNum(node_t* node)
{
    node_t* new_node = MakeNode();
    (new_node->value).op_num = 0;
    new_node->type = NUM;
    return new_node;
}

node_t* DerivativeOfVar(node_t* node)
{
    node_t* new_node = MakeNode();
    (new_node->value).op_num = 1;
    new_node->type = NUM;
    return new_node;
}

node_t* DerivativeOfDeg(node_t* node)
{
    node_t* new_node = MakeNode();
    if ((node->left)->type == VAR && (node->right)->type == NUM)
    {
        node_t* node_1 = MakeNode();
        node_1->type = NUM;
        (node_1->value).op_num = 1; 
        new_node = NewNode(OP, "*", c(node->right), NewNode(OP, "^", c(node->left), NewNode(OP, "-", c(node->right), node_1)));
    }
    return new_node;
}

node_t* DerivativeForTask(node_t* node)
{
    node_t* new_node = MakeNode();

    if (node->left)
        new_node->left = DerivativeForTask(node->left);

    if (node->right)
        new_node->right = DerivativeForTask(node->right);

    if (node->type == OP)
    {
        new_node->type = OP;
        int mul = strncmp("*", (node->value).op_name, 1);
        int deg = strncmp("^", (node->value).op_name, 1);

        if (!mul)
            return DerivativeOfMul(node);

        if (!deg)
            return DerivativeOfDeg(node);

        (new_node->value).op_name = (node->value).op_name;
        (new_node->value).op_num = (node->value).op_num;
        return new_node;
    }

    else if (node->type == NUM)
    {
        new_node = DerivativeOfNum(node);
        return new_node;
    }

    else if (node->type == VAR)
    {
        new_node = DerivativeOfVar(node);
        return new_node;
    }

    return nullptr;
}

node_t* DerivativeOfMul(node_t* node)
{
    return NewNode(OP, "+", NewNode(OP, "*", d(node->left), c(node->right)), NewNode(OP, "*", c(node->left), d(node->right)));
}

node_t* MakeCopyOfBranch(node_t* node)
{
    node_t* new_node = MakeNode();

    if (node->left)
        new_node->left = MakeCopyOfBranch(node->left);

    if (node->right)
        new_node->right = MakeCopyOfBranch(node->right);

    return node;
}

node_t* NewNode(typee type, char* operation, node_t* left_node, node_t* right_node)
{
    node_t* new_node = MakeNode();
    new_node->type = type;
    (new_node->value).op_name = operation;
    new_node->left = left_node;
    new_node->right = right_node;
    return new_node;
}