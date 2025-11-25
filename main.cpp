#include "headers/dump_tree.h"
#include "headers/input_tree.h"
#include "headers/tree_operations.h"
#include "headers/calculations_in_tree.h"

int main()
{
    FILE* filee = fopen("dump_res/graph_dump.dot", "w");
    FILE* tex_filee = fopen("dump_res/tex_dump.tex", "w");

    int size = GetSizeOfInputFile("input_and_output_files/input_data");
    char* buffer = PutTreeFromFileToBuffer(size);
    int pos = 0;
    node_t* new_node = ReadNode(&pos, buffer);
    FillPrevValues(new_node);
    node_t* i = DerivativeForTask(new_node);
    DumpTree(i, filee);
    TexTreeDump(new_node, tex_filee);
}