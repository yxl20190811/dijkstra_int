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

typedef struct tagTMemoryPool {
	char* m_buf;
	unsigned long long m_len;
}TMemoryPool;

typedef struct tagDijkstra {
	TNode*** m_dir;
	unsigned m_NodeCount;
	TMemoryPool m_pool;
}TDijkstra;



void createDijkstra(TDijkstra* g);
void AddEdge(TDijkstra*  g, unsigned a, unsigned b);
int spf(TDijkstra* g, unsigned a, unsigned b, unsigned* ret, unsigned retSize);
void destroyDijkstra(TDijkstra* g);

