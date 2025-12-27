#include "TDijkstra.h"
#include <malloc.h>
#include <memory.h>

const unsigned DirMask = 0xFFFFFFF;
const unsigned DirMov = 4;
const unsigned PageMask = 0xF;

TDijkstra* createDijkstra() {
	TDijkstra* g = (TDijkstra*)malloc(sizeof(TDijkstra));
	g->m_dir = (TNode***)malloc(sizeof(void*)*(DirMask+1));
	memset(g->m_dir, 0 , sizeof(void*) * (DirMask + 1));
	g->m_NodeCount = 0;
	return g;
}

TNode* AddNode(TDijkstra* g, unsigned  id) {
	unsigned PageId = (id >> DirMov);
	unsigned PageOffset = (id & PageMask);
	TNode*** pagePtr = &(g->m_dir[PageId]);
	if (0 == *pagePtr) {
		*pagePtr = (TNode**)malloc((PageMask + 1) * sizeof(void*));
		memset(*pagePtr, 0, (PageMask + 1) * sizeof(void*));
	}
	
	TNode** nodePtr = &((*pagePtr)[PageOffset]);
	if (NULL == *nodePtr) {
		*nodePtr = (TNode*)malloc(sizeof(TNode));
		(*nodePtr)->m_EdgeLst = NULL;
		(*nodePtr)->m_id = id;
		++g->m_NodeCount;
	}
	return *nodePtr;
}
volatile int spin_lock = 0;
void AddEdge1(TNode* aNode, TNode* zNode) {
	TEdge* edge = (TEdge*)malloc(sizeof(TEdge));
	edge->m_zNode = zNode;
	edge->m_next = aNode->m_EdgeLst;
	aNode->m_EdgeLst = edge;
}

void AddEdge(TDijkstra* g, unsigned  a, unsigned  z) {
	TNode* aNode = AddNode(g, a);
	TNode* zNode = AddNode(g, z);
	AddEdge1(aNode, zNode);
}

int spf(TDijkstra* g, unsigned a, unsigned z, unsigned* ret, unsigned retSize) {
	TNode* aNode = AddNode(g, a);
	TNode* zNode = AddNode(g, z);
	TNode* OpenLstHead = aNode;
	TNode* OpenLstTail = aNode;
	unsigned* prev = (unsigned*)malloc(sizeof(unsigned)* g->m_NodeCount);
	memset(prev,0, sizeof(unsigned) * g->m_NodeCount);
	unsigned* dis = (unsigned*)malloc(sizeof(unsigned) * g->m_NodeCount);
	memset(dis, 0xff, sizeof(unsigned) * g->m_NodeCount);

	prev[a] = 0;
	dis[a] = 0;
	while(OpenLstHead){
		TNode* curNode = OpenLstHead;
		OpenLstHead = OpenLstHead->m_OpenLstNext;
		if (z == curNode->m_id) {
			dis[z];
		}
		TEdge* curEdge = curNode->m_EdgeLst;
		while(curEdge){
			TNode* nextNode = curEdge->m_zNode;
			curEdge = curEdge->m_next;
			if (dis[nextNode->m_id] >= dis[curNode->m_id]) {
				continue;
			}
			dis[nextNode->m_id] = dis[curNode->m_id] + 1;
			prev[nextNode->m_id] = curNode->m_id;

			nextNode->m_OpenLstNext = NULL;
			OpenLstTail->m_OpenLstNext = nextNode;
			OpenLstTail = nextNode;
		}
	}

	return 0;
}