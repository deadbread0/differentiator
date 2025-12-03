#ifndef FOR_INCLUDE
#include "types.h"
#endif
#ifndef FOR_CONST 
#include "const.h"
#endif

void DumpGraphNode(node_t* node, FILE* filee);
void DumpTree(node_t* node, FILE* filee);
void DumpGraphNode(node_t* node, FILE* filee);
void MakeCommunicationBetweenNodes(node_t* node, FILE* filee);
void TexNodeDump(node_t* node, FILE* filee);
void TexTreeDump(node_t* node, FILE* filee);
void Outputhtml(int fun_counter);
void TexEnd(node_t* node, FILE* filee);
void TexStart(node_t* node, FILE* filee);
