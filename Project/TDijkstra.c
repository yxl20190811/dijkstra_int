#include "TDijkstra.h"
#include <malloc.h>
#include <memory.h>
unsigned MaxNodes = 10000 * 10000;  // 最大节点数，根据您的main.c中的图大小
unsigned long long max = 80ULL * 1024 * 1024 * 1024;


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
	g->m_nodes = (TNode**)PopFromMemoryPool(&g->m_pool, sizeof(TNode*) * MaxNodes);
	memset(g->m_nodes, 0, sizeof(TNode*) * MaxNodes);
	g->m_NodeCount = 0;
	g->m_MaxNodeId = 0;
	g->m_pool.m_len = 0;
}



void destroyMemoryPool(TMemoryPool* pool) {
	MemoryBlock* cur = pool->blocks;
	MemoryBlock* tmp = NULL;
	while (cur) {
		tmp = cur;
		cur = cur->next;
		free(tmp);
	}
}
void destroyDijkstra(TDijkstra* g) {
	destroyMemoryPool(&g->m_pool);
}

int spf(TDijkstra* g, unsigned a, unsigned z, unsigned* ret, unsigned retSize) {
	// AddNode(g, a) 展开，包括PopFromMemoryPool逻辑
    TNode* aNode;
    if (a >= MaxNodes) {
        aNode = NULL; /* ID超出范围 */
    } else {
        if (NULL == g->m_nodes[a]) {
            /* PopFromMemoryPool(&(g)->m_pool, sizeof(TNode)) 展开 */
            char* aNodeMem;
            if (sizeof(TNode) > g->m_pool.m_len) {
                if(sizeof(TNode) >= max){
                    MemoryBlock* block = (MemoryBlock*)malloc(sizeof(TNode) + sizeof(MemoryBlock));
                    block->next = g->m_pool.blocks;
                    g->m_pool.blocks = block;
                    aNodeMem = (char*)block + sizeof(MemoryBlock);
                } else {
                    g->m_pool.m_len = max;
                    MemoryBlock* block = (MemoryBlock*)malloc(max + sizeof(MemoryBlock));
                    block->next = g->m_pool.blocks;
                    g->m_pool.blocks = block;
                    g->m_pool.m_buf = (char*)block + sizeof(MemoryBlock);
                    aNodeMem = g->m_pool.m_buf;
                    g->m_pool.m_buf += sizeof(TNode);
                    g->m_pool.m_len -= sizeof(TNode);
                }
            } else {
                aNodeMem = g->m_pool.m_buf;
                g->m_pool.m_buf += sizeof(TNode);
                g->m_pool.m_len -= sizeof(TNode);
            }
            g->m_nodes[a] = (TNode*)aNodeMem;
            g->m_nodes[a]->m_EdgeLst = NULL;
            g->m_nodes[a]->m_id = a;
            g->m_nodes[a]->m_index = g->m_NodeCount;
            ++g->m_NodeCount;
        }
        aNode = g->m_nodes[a];
    }

    // AddNode(g, z) 展开，包括PopFromMemoryPool逻辑
    TNode* zNode;
    if (z >= MaxNodes) {
        zNode = NULL; /* ID超出范围 */
    } else {
        if (NULL == g->m_nodes[z]) {
            /* PopFromMemoryPool(&(g)->m_pool, sizeof(TNode)) 展开 */
            char* zNodeMem;
            if (sizeof(TNode) > g->m_pool.m_len) {
                if(sizeof(TNode) >= max){
                    MemoryBlock* block = (MemoryBlock*)malloc(sizeof(TNode) + sizeof(MemoryBlock));
                    block->next = g->m_pool.blocks;
                    g->m_pool.blocks = block;
                    zNodeMem = (char*)block + sizeof(MemoryBlock);
                } else {
                    g->m_pool.m_len = max;
                    MemoryBlock* block = (MemoryBlock*)malloc(max + sizeof(MemoryBlock));
                    block->next = g->m_pool.blocks;
                    g->m_pool.blocks = block;
                    g->m_pool.m_buf = (char*)block + sizeof(MemoryBlock);
                    zNodeMem = g->m_pool.m_buf;
                    g->m_pool.m_buf += sizeof(TNode);
                    g->m_pool.m_len -= sizeof(TNode);
                }
            } else {
                zNodeMem = g->m_pool.m_buf;
                g->m_pool.m_buf += sizeof(TNode);
                g->m_pool.m_len -= sizeof(TNode);
            }
            g->m_nodes[z] = (TNode*)zNodeMem;
            g->m_nodes[z]->m_EdgeLst = NULL;
            g->m_nodes[z]->m_id = z;
            g->m_nodes[z]->m_index = g->m_NodeCount;
            ++g->m_NodeCount;
        }
        zNode = g->m_nodes[z];
    }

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