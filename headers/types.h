#define FOR_INCLUDE
#include <stdio.h>
enum typee 
{
    OP,
    VAR, 
    NUM
};

enum operation
{
    ADD,
    MUL,
    SUB,
    DIV,
    SIN,
    COS,
    TG,
    CTG,
    LN,
    DEG
};

struct typee_t
{
    typee t_num;
    char* t_name;
};

struct operation_t
{
    double op_num;
    char* op_name;
};

struct node_t
{
    typee type;
    operation_t value;
    node_t* left;
    node_t* right;
    node_t* prev;
};