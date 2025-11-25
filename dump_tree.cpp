#include <stdio.h>
#include <assert.h>

#include "headers/dump_tree.h"
// #include "types.h"

void DumpTree(node_t* node, FILE* filee)
{
    assert(node != nullptr);
    assert(filee != nullptr);
    // printf("2");
    fprintf(filee, "digraph {\nrankdir=HR;\n");
    // printf("3");
    DumpGraphNode(node, filee);
    // printf("4");
    MakeCommunicationBetweenNodes(node, filee);
    // printf("5");
    fprintf(filee, "}\n");

}

void DumpGraphNode(node_t* node, FILE* filee)
{
    assert(node != nullptr);
    assert(filee != nullptr);

    if (node->left)
        DumpGraphNode(node->left, filee);
    if (node->right)
        DumpGraphNode(node->right, filee);

    switch (node->type)
    {
        case OP: fprintf(filee, "%u [shape=record; style = filled; fillcolor = \"#c0f2f2ff\"; color = \"#4682B4\"; label = \"{<f2>op|%s}|{<f0>left \\n %x}|{<f1>right\\n %x}|{prev\\n %x}\"];\n", node, (node->value).op_name, node->left, node->right, node->prev); break;
        case VAR: fprintf(filee, "%u [shape=record; style = filled; fillcolor = \"#c6c0f2ff\"; color = \"#6746b4ff\"; label = \"{<f2>var|%s}|{<f0>left \\n %x}|{<f1>right\\n %x}|{prev\\n %x}\"];\n", node, (node->value).op_name, node->left, node->right, node->prev); break;
        case NUM: fprintf(filee, "%u [shape=record; style = filled; fillcolor = \"#e5f2c0ff\"; color = \"#a9b446ff\"; label = \"{<f2>num|%lg}|{<f0>left \\n %x}|{<f1>right\\n %x}|{prev\\n %x}\"];\n", node, (node->value).op_num, node->left, node->right, node->prev); break;
    }
}

void MakeCommunicationBetweenNodes(node_t* node, FILE* filee)
{
    assert(node != nullptr);
    assert(filee != nullptr);

    if (node->left)
    {
        fprintf(filee, "%u: <f0> -> %u: <f2> ", node, node->left);
        MakeCommunicationBetweenNodes(node->left, filee);
    }

    if (node->right)
    {
        fprintf(filee, "%u: <f1> -> %u: <f2> ", node, node->right);
        MakeCommunicationBetweenNodes(node->right, filee);
    }
}

void TexTreeDump(node_t* node, FILE* filee)
{
    fprintf(filee, "\\documentclass{article}\n\\usepackage{graphicx}\n\\begin{document}\n\\maketitle\n\\section{}\n\\(");
    TexNodeDump(node, filee);
    fprintf(filee, "\\)\n\\end{document}\n");
}

void TexNodeDump(node_t* node, FILE* filee)
{
    if (node->left)
    {
        fprintf(filee, "(");
        TexNodeDump(node->left, filee);
    }
    switch (node->type)
    {
        case OP:  fprintf(filee, "%s", (node->value).op_name); break;
        case VAR: fprintf(filee, "%s", (node->value).op_name); break;
        case NUM: fprintf(filee, "%lg", (node->value).op_num); break;
    }
    if (node->right)
    {
        TexNodeDump(node->right, filee);
        fprintf(filee, ")");
    }
}

void ChooseOperationTex(node_t* node, FILE* filee)
{
    switch ((operation)(node->value).op_num)
    {
        case ADD: fprintf(filee, "+"); break;
        case MUL: fprintf(filee, "*"); break;
        case SUB: fprintf(filee, "-"); break;
        case DIV: fprintf(filee, "/"); break;
    } 
}