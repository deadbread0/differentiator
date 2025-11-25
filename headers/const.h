#ifndef FOR_INCLUDE
#include "types.h"
#endif
const char* const_filee_name = "input_and_output_files/input_data";

typee_t struct_of_types[] = {{OP, (char*)"op"},
                             {VAR, (char*)"var"},
                             {NUM, (char*)"num"}};
        
operation_t struct_of_operations[] = {{ADD, (char*)"+"},
                                      {MUL, (char*)"*"},
                                      {SUB, (char*)"-"},
                                      {DIV, (char*)"/"},
                                      {SIN, (char*)"sin"},
                                      {COS, (char*)"cos"},
                                      {TG, (char*)"tg"},
                                      {CTG, (char*)"ctg"},
                                      {LN, (char*)"ln"},
                                      {DEG, (char*)"^"}};