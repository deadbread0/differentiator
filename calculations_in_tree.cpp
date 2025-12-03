#include "headers/calculations_in_tree.h"
#include "headers/tree_operations.h"
#include <cstdlib>
#include <cstring>
#include <assert.h>
#include <cmath>

node_t* DerivativeOfNum(node_t* node)
{
    assert(node != nullptr);

    node_t* new_node = MakeNode();
    (new_node->value).op_num = 0;
    new_node->type = NUM;
    return new_node;
}

node_t* DerivativeOfVar(node_t* node)
{
    assert(node != nullptr);

    node_t* new_node = MakeNode();
    (new_node->value).op_num = 1;
    new_node->type = NUM;
    return new_node;
}

node_t* DerivativeOfSin(node_t* node)
{
    assert(node != nullptr);

    return NewNode(OP, (char*)MUL, NewNode(OP, (char*)COS, c(node->left), nullptr), DerivativeForTask(c(node->left)));
}

node_t* DerivativeOfCos(node_t* node)
{
    assert(node != nullptr);

    node_t* node1 = MakeNode();
    node1->type = NUM;
    (node1->value).op_num = -1;

    return NewNode(OP, (char*)MUL, NewNode(OP, (char*)MUL, NewNode(OP, (char*)SIN, c(node->left), nullptr), node1), DerivativeForTask(c(node->left)));
}

node_t* DerivativeOfDeg(node_t* node)
{
    assert(node != nullptr);

    if ((node->left)->type == VAR && (node->right)->type == NUM)
    {
        node_t* node_1 = MakeNode();
        node_1->type = NUM;
        (node_1->value).op_num = 1; 
        node_t* new_node = NewNode(OP, (char*)MUL, c(node->right), NewNode(OP, (char*)DEG, c(node->left), NewNode(OP, (char*)SUB, c(node->right), node_1)));
        return new_node;
    }
    return nullptr;
}

node_t* DerivativeForTask(node_t* node)
{
    assert(node != nullptr);

    node_t* new_node = MakeNode();

    if (node->left)
        new_node->left = DerivativeForTask(node->left);

    if (node->right)
        new_node->right = DerivativeForTask(node->right);

    if (node->type == OP)
    {
        new_node->type = OP;
        int mul = strncmp(MUL, (node->value).op_name, MAX_LEN_OF_OPERATION);
        int deg = strncmp(DEG, (node->value).op_name, MAX_LEN_OF_OPERATION);
        int sin = strncmp(SIN, (node->value).op_name, MAX_LEN_OF_OPERATION);
        int cos = strncmp(COS, (node->value).op_name, MAX_LEN_OF_OPERATION);

        if (!mul)
            return DerivativeOfMul(node);

        if (!deg)
            return DerivativeOfDeg(node);

        if (!sin)
            return DerivativeOfSin(node);
        
        if (!cos)
            return DerivativeOfCos(node);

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
    assert(node != nullptr);

    return NewNode(OP, (char*)ADD, NewNode(OP, (char*)MUL, d(node->left), c(node->right)), NewNode(OP, (char*)MUL, c(node->left), d(node->right)));
}

node_t* MakeCopyOfBranch(node_t* node)
{
    assert(node != nullptr);

    node_t* new_node = MakeNode();

    if (node->left)
        new_node->left = MakeCopyOfBranch(node->left);

    if (node->right)
        new_node->right = MakeCopyOfBranch(node->right);

    new_node->type = node->type;
    new_node->value = node->value;
    return new_node;
}

node_t* NewNode(typee type, char* operation, node_t* left_node, node_t* right_node)
{
    assert(operation != nullptr);

    node_t* new_node = MakeNode();
    new_node->type = type;
    (new_node->value).op_name = operation;
    new_node->left = left_node;
    new_node->right = right_node;
    return new_node;
}

node_t* ConstantOptimization(node_t* node, FILE* filee)
{
    assert(node != nullptr);

    int amount_of_nodes = 0, new_amount_of_nodes = 0;
    FindAmountOfNodes(&amount_of_nodes, node);
    // TexTreeDump(neww, filee);
    while (amount_of_nodes != new_amount_of_nodes)
    {
        amount_of_nodes = new_amount_of_nodes;
        new_amount_of_nodes = 0;
        BodyOfConstantOptimisation(node, filee);
        fprintf(filee, "\\(\n");
        TexNodeDump(node, filee);/////
        fprintf(filee, "\\)\\\\\n");
        FindAmountOfNodes(&new_amount_of_nodes, node);
    }

    return node;
}

node_t* BodyOfConstantOptimisation(node_t* node, FILE* filee)
{
    assert(node != nullptr);
    int amount_of_operations = sizeof(struct_of_operations) / sizeof(struct_of_operations[0]);

    if (node->left && node->right && LEFT_TYPE == NUM && RIGHT_TYPE == NUM)
    {
        for (int i = 0; i < amount_of_operations; i++)
        {
            if (!strncmp(struct_of_operations[i].name, (node->value).op_name, MAX_LEN_OF_OPERATION))
            {
                (node->value).op_num = (struct_of_operations[i].ptr)(LEFT_NUM, RIGHT_NUM);
                break;
            }
        }

        node->type = NUM; 
        free(node->left);
        free(node->right);
        node->left = nullptr;
        node->right = nullptr;
    }

    else if (node->left && node->right && 
            (((LEFT_TYPE == NUM || LEFT_TYPE == VAR) && ((node->left)->value).op_num == 0) || 
            ((RIGHT_TYPE == NUM || RIGHT_TYPE == VAR) && ((node->right)->value).op_num == 0)))
    {
        for (int i = 0; i < amount_of_operations; i++)
        {
            if (!strncmp(MUL, (node->value).op_name, MAX_LEN_OF_OPERATION))
            {
                node->type = NUM;
                (node->value).op_num = 0;
                node->left = nullptr;
                node->right = nullptr;
                break;
            }
        } 
    }

    // else if (node->left && ((node->left)->value).op_num == 1)
    // {
    //         if (!strncmp(MUL, (node->value).op_name, MAX_LEN_OF_OPERATION))
    //         {
    //             free(node->left);
    //             node->left = nullptr;
    //         }
    // }

    // else if (node->right && ((node->right)->value).op_num == 1)
    // {
    //         if (!strncmp(MUL, (node->value).op_name, MAX_LEN_OF_OPERATION))
    //         {
    //             free(node->right);
    //             node->right = nullptr;
    //         }
    // }

    if (node->left)
        BodyOfConstantOptimisation(node->left, filee);

    if (node->right)
        BodyOfConstantOptimisation(node->right, filee);
    
    return node;
}

void FindAmountOfNodes(int* amount, node_t* node)
{
    (*amount)++;

    if (node->left)
        FindAmountOfNodes(amount, node->left);

    if (node->right)
        FindAmountOfNodes(amount, node->right);
}

double AddNum(double num1, double num2)
{
    return num1 + num2;
}

double MulNum(double num1, double num2)
{
    return num1 * num2;
}

double SubNum(double num1, double num2)
{
    return num1 - num2;
}

double DivNum(double num1, double num2)
{
    return num1 / num2;
}

double DegNum(double num1, double num2)
{
    return pow(num1, num2);
}