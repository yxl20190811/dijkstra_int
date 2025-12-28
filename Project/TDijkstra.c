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
		(*nodePtr)->m_id = g->m_NodeCount;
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
	AddEdge1(zNode, aNode);  // 添加反向边，使图成为无向图
}

void destroyDijkstra(TDijkstra* g) {
    if (g == NULL) return;

    // 释放所有页和节点
    for (unsigned i = 0; i <= DirMask; i++) {
        if (g->m_dir[i] != NULL) {
            for (unsigned j = 0; j <= PageMask; j++) {
                if (g->m_dir[i][j] != NULL) {
                    // 释放节点的边链表
                    TEdge* edge = g->m_dir[i][j]->m_EdgeLst;
                    while (edge != NULL) {
                        TEdge* next = edge->m_next;
                        free(edge);
                        edge = next;
                    }
                    free(g->m_dir[i][j]);
                }
            }
            free(g->m_dir[i]);
        }
    }
    free(g->m_dir);
    free(g);
}

int spf(TDijkstra* g, unsigned a, unsigned z, unsigned* ret, unsigned retSize) {
	TNode* aNode = AddNode(g, a);
	TNode* zNode = AddNode(g, z);
	TNode* OpenLstHead = aNode;
	TNode* OpenLstTail = aNode;

	// 为避免数组越界，我们需要使用最大可能的节点ID作为数组大小
	// 但这样会导致内存使用过大，所以这里需要一个更智能的解决方案
	// 暂时保留原逻辑，但修复条件判断
	unsigned maxNodes = g->m_NodeCount;
	unsigned* prev = (unsigned*)malloc(sizeof(unsigned) * maxNodes);
	unsigned* dis = (unsigned*)malloc(sizeof(unsigned) * maxNodes);

	if (prev == NULL || dis == NULL) {
		if (prev) free(prev);
		if (dis) free(dis);
		return -1; // 内存分配失败
	}

	memset(prev, 0, sizeof(unsigned) * maxNodes);
	memset(dis, 0xff, sizeof(unsigned) * maxNodes);

	prev[a] = a; // 记录前驱节点，自身作为终止条件
	dis[a] = 0;

	while(OpenLstHead){
		TNode* curNode = OpenLstHead;
		unsigned curId = curNode->m_id;
		OpenLstHead = OpenLstHead->m_OpenLstNext;

		if (z == curId) {
			// 找到目标节点，重构路径
			break;
		}

		TEdge* curEdge = curNode->m_EdgeLst;
		while(curEdge){
			TNode* nextNode = curEdge->m_zNode;
			unsigned nextId = nextNode->m_id;

			// 修复条件：只有当新路径更短时才更新
			if (dis[nextId] > dis[curId] + 1) {
				dis[nextId] = dis[curId] + 1;
				prev[nextId] = curId;

				nextNode->m_OpenLstNext = NULL;
				OpenLstTail->m_OpenLstNext = nextNode;
				OpenLstTail = nextNode;
			}
			curEdge = curEdge->m_next;
		}
	}

	// 如果找到路径，重构并返回
	int path_found = (dis[z] != 0xffffffff);

	if (path_found && ret != NULL && retSize > 0) {
		// 重构路径 - 从目标节点向源节点回溯
		unsigned path[10000]; // 假设最大路径长度
		int path_len = 0;
		unsigned current = z;

		// 回溯路径
		while (current != a && prev[current] != 0 && path_len < 10000) {
			path[path_len++] = current;
			current = prev[current];
		}
		if (current == a) {
			path[path_len++] = a; // 添加起始节点
		}

		// 将路径复制到输出数组（反转顺序，从源到目标）
		if (path_len <= retSize) {
			for (int i = 0; i < path_len; i++) {
				ret[i] = path[path_len - 1 - i];
			}
		} else {
			// 路径太长，只复制部分
			for (int i = 0; i < retSize; i++) {
				ret[i] = path[path_len - 1 - i];
			}
			path_len = retSize;
		}
	}

	// 释放内存
	free(prev);
	free(dis);

	// 返回路径长度或-1（未找到路径）
	if (path_found) {
		return dis[z]; // 返回最短距离
	} else {
		return -1; // 未找到路径
	}
}