#include "TDijkstra.h"
#include <malloc.h>
#include <memory.h>

const unsigned DirMask = 0xFFFFFFF;
const unsigned DirMov = 4;
const unsigned PageMask = 0xF;
const unsigned long long max = 40ULL * 1024 * 1024 * 1024;
char* PopFromMemoryPool(TMemoryPool* pool, unsigned size)
{
	if (size > pool->m_len) {
		if(size >= max){
			// 分配大内存块并添加到链表
			MemoryBlock* block = (MemoryBlock*)malloc(size + sizeof(MemoryBlock));
			block->next = pool->blocks;
			pool->blocks = block;
			return (char*)block + sizeof(MemoryBlock);
		}
		pool->m_len = max;
		MemoryBlock* block = (MemoryBlock*)malloc(max+ sizeof(MemoryBlock));
		block->next = pool->blocks;
		pool->blocks = block;
		pool->m_buf = (char*)block + sizeof(MemoryBlock);
	}
	char* ret = pool->m_buf;
	pool->m_buf += size;
	pool->m_len -= size;
	return ret;
}

void createDijkstra(TDijkstra* g) {
	g->m_pool.blocks = NULL;  // 初始化blocks链表为空
	g->m_dir = (TNode***)PopFromMemoryPool(&g->m_pool, sizeof(void*)*(DirMask+1));
	memset(g->m_dir, 0 , sizeof(void*) * (DirMask + 1));
	g->m_NodeCount = 0;
	g->m_pool.m_len = 0;
}

TNode* AddNode(TDijkstra* g, unsigned  id) {
	unsigned PageId = (id >> DirMov);
	unsigned PageOffset = (id & PageMask);
	TNode*** pagePtr = &(g->m_dir[PageId]);
	if (0 == *pagePtr) {
		*pagePtr = (TNode**)PopFromMemoryPool(&g->m_pool, (PageMask + 1) * sizeof(void*));
		memset(*pagePtr, 0, (PageMask + 1) * sizeof(void*));
	}
	
	TNode** nodePtr = &((*pagePtr)[PageOffset]);
	if (NULL == *nodePtr) {
		*nodePtr = (TNode*)PopFromMemoryPool(&g->m_pool, sizeof(TNode));
		(*nodePtr)->m_EdgeLst = NULL;
		(*nodePtr)->m_id = id;
		(*nodePtr)->m_index = g->m_NodeCount;
		++g->m_NodeCount;
	}
	return *nodePtr;
}

void AddEdge1(TDijkstra* g, TNode* aNode, TNode* zNode) {
	TEdge* edge = (TEdge*)PopFromMemoryPool(&g->m_pool, sizeof(TEdge));
	edge->m_zNode = zNode;
	edge->m_next = aNode->m_EdgeLst;
	aNode->m_EdgeLst = edge;
}

void AddEdge(TDijkstra* g, unsigned  a, unsigned  z) {
	TNode* aNode = AddNode(g, a);
	TNode* zNode = AddNode(g, z);
	AddEdge1(g, aNode, zNode);
	//AddEdge1(zNode, aNode);  // 添加反向边，使图成为无向图
}

void destroyDijkstra(TDijkstra* g) {
    if (g == NULL) return;

    // 释放内存池中的大内存块
    MemoryBlock* current = g->m_pool.blocks;
    while(current != NULL) {
        free(current->ptr);
        MemoryBlock* temp = current;
        current = current->next;
        free(temp);
    }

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
	TNode** prev = (TNode**)malloc(sizeof(void*) * maxNodes);
	unsigned* dis = (unsigned*)malloc(sizeof(unsigned) * maxNodes);

	if (prev == NULL || dis == NULL) {
		if (prev) free(prev);
		if (dis) free(dis);
		return -1; // 内存分配失败
	}

	memset(prev, 0, sizeof(void*) * maxNodes);
	memset(dis, 0xff, sizeof(unsigned) * maxNodes);

	prev[aNode->m_index] = NULL; // 记录前驱节点，自身作为终止条件
	dis[aNode->m_index] = 0;

	while(OpenLstHead){
		TNode* curNode = OpenLstHead;
		unsigned curIndex = curNode->m_index;
		

		if (zNode->m_index == curIndex) {
			// 找到目标节点，重构路径
			break;
		}

		TEdge* curEdge = curNode->m_EdgeLst;
		while(curEdge){
			TNode* nextNode = curEdge->m_zNode;
			unsigned nextIndex = nextNode->m_index;

			// 修复条件：只有当新路径更短时才更新
			if (dis[nextIndex] > dis[curIndex] + 1) {
				dis[nextIndex] = dis[curIndex] + 1;
				prev[nextIndex] = curNode;

				nextNode->m_OpenLstNext = NULL;
				OpenLstTail->m_OpenLstNext = nextNode;
				OpenLstTail = nextNode;
			}
			curEdge = curEdge->m_next;
		}
		OpenLstHead = OpenLstHead->m_OpenLstNext;
	}

	// 如果找到路径，重构并返回
	int path_found = dis[zNode->m_index];

	if (path_found && ret != NULL && retSize > path_found) {
		TNode* cur = zNode;
		unsigned count = path_found;
		while (cur) {
			ret[count] = cur->m_id;
			--count;
			cur = prev[cur->m_index];
		}
		
	}

	// 释放内存
	free(prev);
	free(dis);

	// 返回路径长度或-1（未找到路径）
	if (path_found) {
		return path_found; // 返回最短距离
	} else {
		return -1; // 未找到路径
	}
}