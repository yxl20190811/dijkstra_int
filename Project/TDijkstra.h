#pragma once
typedef struct tagTEdge TEdge;
typedef struct tagTNode TNode;
typedef struct tagTNode {
	unsigned m_id;
	unsigned m_index;
	TNode* m_OpenLstNext;
	TEdge* m_EdgeLst;
}TNode;

typedef struct tagTEdge {
	TNode* m_zNode;
	struct tagTEdge* m_next;
}TEdge;

typedef struct tagMemoryBlock {
    void* ptr;
    struct tagMemoryBlock* next;
} MemoryBlock;

typedef struct tagTMemoryPool {
	char* m_buf;
	unsigned long long m_len;
    MemoryBlock* blocks;  // 添加链表头，跟踪所有大内存块
}TMemoryPool;

typedef struct tagDijkstra {
	TNode** m_nodes;        // 一级缓存，直接通过ID索引
	unsigned m_NodeCount;
	unsigned m_MaxNodeId;   // 记录最大节点ID
	TMemoryPool m_pool;
}TDijkstra;



void createDijkstra(TDijkstra* g);
void AddEdge(TDijkstra*  g, unsigned a, unsigned b);
int spf(TDijkstra* g, unsigned a, unsigned b, unsigned* ret, unsigned retSize);
void destroyDijkstra(TDijkstra* g);

