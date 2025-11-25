#include "headers/const.h"
#include "headers/input_tree.h"
#include "headers/tree_operations.h"

char* PutTreeFromFileToBuffer(int size)
{
    // assert(error != nullptr);

    // int size = GetSizeOfInputFile(const_filee_name);
    char* buffer = (char*)calloc(size, sizeof(char));//

    // if (!buffer)
    //     *error = MEMORY_ALLOCATION;

    FILE* filee = fopen(const_filee_name, "r");
    buffer = fgets(buffer, size, filee);

    // if (!buffer)
    //     *error = PROBLEMS_WITH_READING_FILE;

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

        // (*pos)++;
        // new_node->data = ReturnDataOfNode(pos, buffer, error);
        DefineTypeAndValueOfNode(pos, buffer, new_node);
        // (*pos)++;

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

    // if (!node_data)
    //     *error = MEMORY_ALLOCATION;

    int i = 0;

    while(buffer[*pos] == ' ')
            (*pos)++;

    while(buffer[*pos] != ' ')
    {        
        node_value[i] = buffer[*pos];
        // printf("-%c-", node_value[i]);
        i++;
        (*pos)++;
    }

    // printf("!%s!\n", node_value);

    int amount_of_operations = sizeof(struct_of_operations) / sizeof(struct_of_operations[0]);
    for (int j = 0; j < amount_of_operations; j++)
    {
        if (strncmp(struct_of_operations[j].op_name, node_value, 10) == 0)
        {
            node->type = OP;
            (node->value).op_name = struct_of_operations[j].op_name;
            (node->value).op_num = struct_of_operations[j].op_num;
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
    // (*pos)++;
    // return node_data;
}

// void AddNewElemInDataBase(node_t* node, FILE* filee)
// {
//     assert(node != nullptr);
//     assert(filee != nullptr);

//     fprintf(filee, "(");
//     fprintf(filee, " \"%s\" ", node->data);

//     if (!node->left && !node->right)
//         fprintf(filee, "nil nil ");//const nil nil
        
//     if (node->left)
//         AddNewElemInDataBase(node->left, filee);
        
//     if (node->right)
//         AddNewElemInDataBase(node->right, filee);
        
//     fprintf(filee, ")");
// }

