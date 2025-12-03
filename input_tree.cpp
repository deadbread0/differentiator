#include "headers/input_tree.h"
#include "headers/tree_operations.h"


char* PutTreeFromFileToBuffer(int size)
{
    char* buffer = (char*)calloc(size, sizeof(char));//

    if (!buffer)
    {
        printf("memory allocation error, try again\n");
        return nullptr;
    }

    FILE* filee = fopen("input_and_output_files/input_data", "r");
    buffer = fgets(buffer, size, filee);

    if (!buffer)
    {
        printf("problems with reading file, try again\n");
        return nullptr;
    }

    fclose(filee);
    return buffer;
}

int GetSizeOfInputFile(const char* file_name)
{
    assert(file_name != nullptr);

    struct stat StructStat;
    stat(file_name, &StructStat);
    return StructStat.st_size;
}

node_t* ReadNode(int* pos, char* buffer)
{
    assert(pos != nullptr);
    assert(buffer != nullptr);

    if (buffer[*pos] == ' ')
        (*pos)++;

    // printf("-%c-", buffer[*pos]);
    if (buffer[*pos] == '(')
    {
        node_t* new_node = MakeNode();
        // VerifyProgram(error);//
        (*pos)++;

        while(buffer[*pos] != ' ')
            (*pos)++;

        // new_node->data = ReturnDataOfNode(pos, buffer, error);
        DefineTypeAndValueOfNode(pos, buffer, new_node);

        new_node->left = ReadNode(pos, buffer);
        new_node->right = ReadNode(pos, buffer);

        while(buffer[*pos] != ')')
            (*pos)++;

        (*pos)++;

        return new_node;
    }

    if (buffer[*pos] == 'n' && buffer[(*pos) + 1] == 'i' && buffer[(*pos) + 2] == 'l')
        (*pos) += strlen("nil");

    return nullptr;
}

void DefineTypeAndValueOfNode(int* pos, char* buffer, node_t* node)
{
    assert(pos != nullptr);
    assert(buffer != nullptr);
    assert(node != nullptr);

    char* node_value = (char*)calloc(10, sizeof(char));////

    if (!node_value)
    {
        printf("memory allocation error, try again\n");
        return;
    }

    int i = 0;

    while(buffer[*pos] == ' ')
            (*pos)++;

    while(buffer[*pos] != ' ')
    {        
        node_value[i] = buffer[*pos];
        i++;
        (*pos)++;
    }

    int amount_of_operations = sizeof(struct_of_operations) / sizeof(struct_of_operations[0]);
    for (int j = 0; j < amount_of_operations; j++)
    {
        if (strncmp(struct_of_operations[j].name, node_value, 10) == 0)
        {
            node->type = OP;
            (node->value).op_name = (char*)struct_of_operations[j].name;
            // (node->value).op_num = struct_of_operations[j].op_num;
            (*pos)++;
            return;
        }
    }

    if (atof(node_value) != 0 || strncmp(node_value, "0", 1) == 0)
    {
        node->type = NUM;
        (node->value).op_num = atof(node_value);
        (*pos)++;
        return;
    }

    node->type = VAR;
    (node->value).op_name = node_value;
    (*pos)++;
    return;
}

