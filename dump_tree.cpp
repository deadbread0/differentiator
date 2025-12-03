#include <stdio.h>
#include <assert.h>

#include "headers/dump_tree.h"
#include <cstring>

void DumpTree(node_t* node, FILE* filee)
{
    assert(node != nullptr);
    assert(filee != nullptr);

    fprintf(filee, "digraph {\nrankdir=HR;\n");
    DumpGraphNode(node, filee);
    MakeCommunicationBetweenNodes(node, filee);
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
        case OP: fprintf(filee, "%u [shape=record; style = filled; fillcolor = \"#c0f2f2ff\"; color = \"#4682B4\"; label = \"{<f2>op|%s}|{<f0>left \\n %x}|{<f1>right\\n %x}|{prev\\n %x}|{%x}\"];\n", node, (node->value).op_name, node->left, node->right, node->prev, node); break;
        case VAR: fprintf(filee, "%u [shape=record; style = filled; fillcolor = \"#c6c0f2ff\"; color = \"#6746b4ff\"; label = \"{<f2>var|%s}|{<f0>left \\n %x}|{<f1>right\\n %x}|{prev\\n %x}|{%x}\"];\n", node, (node->value).op_name, node->left, node->right, node->prev, node); break;
        case NUM: fprintf(filee, "%u [shape=record; style = filled; fillcolor = \"#e5f2c0ff\"; color = \"#a9b446ff\"; label = \"{<f2>num|%lg}|{<f0>left \\n %x}|{<f1>right\\n %x}|{prev\\n %x}|{%x}\"];\n", node, (node->value).op_num, node->left, node->right, node->prev, node); break;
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

void TexStart(node_t* node, FILE* filee)
{
    fprintf(filee, "\\documentclass{article}\n\\usepackage{graphicx}\n\\begin{document}\n\\maketitle\n\\section{}\n");
}

void TexEnd(node_t* node, FILE* filee)
{
    fprintf(filee, "\n\\end{document}\n");
}

void TexTreeDump(node_t* node, FILE* filee)
{
    fprintf(filee, "\\documentclass{article}\n\\usepackage{graphicx}\n\\begin{document}\n\\maketitle\n\\section{}\n\\(");
    TexNodeDump(node, filee);
    fprintf(filee, "\\)\n\\end{document}\n");
}

void TexNodeDump(node_t* node, FILE* filee)
{
    assert(node != nullptr);
    assert(filee != nullptr);

    
    int counter = 0;
    int amount_of_const_fun = sizeof(arr_of_const_fun) / sizeof(arr_of_const_fun[0]);
    // printf("1");
    if (node->type == OP)
    {
        for (int i = 0; i < amount_of_const_fun; i++)
        {
            // printf("%s\n", (node->value).op_name);
            if (!strncmp(arr_of_const_fun[i], (node->value).op_name, MAX_LEN_OF_OPERATION))
            {
                fprintf(filee, "%s", (node->value).op_name);
                counter++;
                break;
            }
            // printf("%s\n", (node->value).op_name);
            
        }
        if (node->left && node->right && counter == 0)
            fprintf(filee, "(");
    }
    // printf("2");

    if (node->left)
    {
        TexNodeDump(node->left, filee);
    }

    if (node->type == NUM && (node->value).op_num < 0)
        fprintf(filee, "(");

    if (counter == 0)
    {
        switch (node->type)
        {
            case OP:  fprintf(filee, "%s", (node->value).op_name); break;
            case VAR: fprintf(filee, "%s", (node->value).op_name); break;
            case NUM: fprintf(filee, "%lg", (node->value).op_num); break;
        }
    }

    if (node->type == NUM && (node->value).op_num < 0)
        fprintf(filee, ")");

    if (node->right)
    {
        TexNodeDump(node->right, filee);
    }

    if (node->left && node->right && counter == 0)
        fprintf(filee, ")");
    // if (counter != 0) //|| (node->type == OP && counter == 0))
    //     fprintf(filee, ")");
    
}

void Outputhtml(int fun_counter)
{
    FILE* filee_html = fopen("input_and_output_files/HTML_FILE.htm", "w");////

    fprintf(filee_html, 
            "<!DOCTYPE html>\n"
            "<html lang=\"en\">\n"
            "<head>\n"
            "\t<meta charset=\"UTF-8\">\n"
            "\t<meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
            "\t<title>Struct of data: list</title>\n"
            "\t<style>\n"
            "\timg {\n"
            "\t\tmax-width: 100%%;\n"
            "\t\theight: auto;\n"
            "\t\tdisplay: block;\n"
            "\t}\n"
            "\t</style>\n"
            "</head>\n"// C:\Users\kirak\differentiator\dump_res\graph_dump.png
            "<body>\n"
            "\t<h1>Debug page</h1>\n");

    fprintf(filee_html, "\t\t<p>dump call: %d</p>\n", 1);
    fprintf(filee_html, "\t\t<img src=\"C:\\Users\\kirak\\differentiator\\dump_res\\graph_dump.png\" alt=\"graph%d\" class=\"img\">\n", 1);
    for (int i = 2; i <= fun_counter + 1; i++)
    {
        fprintf(filee_html, "\t\t<p>dump call: %d</p>\n", i);
        fprintf(filee_html, "\t\t<img src=\"dump.txt.%d.png\" alt=\"graph%d\" class=\"img\">\n", i, i);
    }

    fprintf(filee_html, "</body>\n</html>\n");
    fclose(filee_html);
}



