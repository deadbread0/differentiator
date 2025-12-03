#include <assert.h> 
#include "headers/tree_operations.h"

void FillPrevValues(node_t* node)
{
    assert(node != nullptr);

    if (node->left)
    {
        (node->left)->prev = node;
        FillPrevValues(node->left);
    }

    if (node->right)
    {
        (node->right)->prev = node;
        FillPrevValues(node->right);
    }
}

node_t* MakeNode()
{
    node_t* new_node = (node_t*)calloc(1, sizeof(node_t));

    if (!new_node)
    {
        printf("memory allocation error, try again\n");
        return nullptr;
    }

    new_node->left = nullptr;
    new_node->right = nullptr;
    new_node->prev = nullptr;

    return new_node;
}