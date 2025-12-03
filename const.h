#ifndef FOR_INCLUDE
#include "types.h"
#endif
#define FOR_CONST
#include "calculations_in_tree.h"

static const int MAX_LEN_OF_OPERATION = 10;
static const char* ADD = "+";
static const char* MUL = "*";
static const char* SUB = "-";
static const char* DIV = "/";
static const char* SIN = "sin";
static const char* COS = "cos";
static const char* TG = "tg";
static const char* CTG = "ctg";
static const char* LN = "ln";
static const char* DEG = "^";
        
static operations struct_of_operations[] = 
{
    {ADD, AddNum}, 
    {MUL, MulNum}, 
    {SUB, SubNum}, 
    {DIV, DivNum}, 
    {SIN, nullptr}, 
    {COS, nullptr}, 
    {TG, nullptr}, 
    {CTG, nullptr}, 
    {LN, nullptr}, 
    {DEG, nullptr}
};

static char* arr_of_const_fun[] = 
{
    (char*)SIN,
    (char*)COS,
    (char*)TG,
    (char*)CTG,
    (char*)LN
};