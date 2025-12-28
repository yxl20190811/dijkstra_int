#pragma once
extern unsigned MaxNodes;  // 最大节点数，根据您的main.c中的图大小
extern unsigned long long max;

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
int spf(TDijkstra* g, unsigned a, unsigned b, unsigned* ret, unsigned retSize);
void destroyDijkstra(TDijkstra* g);

#define AddEdge(g, a, z) do { \
    /* AddNode(g, a) 展开，包括PopFromMemoryPool逻辑 */ \
    TNode* aNode; \
    if (a >= MaxNodes) { \
        aNode = NULL; /* ID超出范围 */ \
    } else { \
        if (NULL == (g)->m_nodes[a]) { \
            /* PopFromMemoryPool(&(g)->m_pool, sizeof(TNode)) 展开 */ \
            char* aNodeMem; \
            if (sizeof(TNode) > (g)->m_pool.m_len) { \
                if(sizeof(TNode) >= max){ \
                    MemoryBlock* block = (MemoryBlock*)malloc(sizeof(TNode) + sizeof(MemoryBlock)); \
                    block->next = (g)->m_pool.blocks; \
                    (g)->m_pool.blocks = block; \
                    aNodeMem = (char*)block + sizeof(MemoryBlock); \
                } else { \
                    (g)->m_pool.m_len = max; \
                    MemoryBlock* block = (MemoryBlock*)malloc(max + sizeof(MemoryBlock)); \
                    block->next = (g)->m_pool.blocks; \
                    (g)->m_pool.blocks = block; \
                    (g)->m_pool.m_buf = (char*)block + sizeof(MemoryBlock); \
                    aNodeMem = (g)->m_pool.m_buf; \
                    (g)->m_pool.m_buf += sizeof(TNode); \
                    (g)->m_pool.m_len -= sizeof(TNode); \
                } \
            } else { \
                aNodeMem = (g)->m_pool.m_buf; \
                (g)->m_pool.m_buf += sizeof(TNode); \
                (g)->m_pool.m_len -= sizeof(TNode); \
            } \
            (g)->m_nodes[a] = (TNode*)aNodeMem; \
            (g)->m_nodes[a]->m_EdgeLst = NULL; \
            (g)->m_nodes[a]->m_id = a; \
            (g)->m_nodes[a]->m_index = (g)->m_NodeCount; \
            ++(g)->m_NodeCount; \
        } \
        aNode = (g)->m_nodes[a]; \
    } \
    \
    /* AddNode(g, z) 展开，包括PopFromMemoryPool逻辑 */ \
    TNode* zNode; \
    if (z >= MaxNodes) { \
        zNode = NULL; /* ID超出范围 */ \
    } else { \
        if (NULL == (g)->m_nodes[z]) { \
            /* PopFromMemoryPool(&(g)->m_pool, sizeof(TNode)) 展开 */ \
            char* zNodeMem; \
            if (sizeof(TNode) > (g)->m_pool.m_len) { \
                if(sizeof(TNode) >= max){ \
                    MemoryBlock* block = (MemoryBlock*)malloc(sizeof(TNode) + sizeof(MemoryBlock)); \
                    block->next = (g)->m_pool.blocks; \
                    (g)->m_pool.blocks = block; \
                    zNodeMem = (char*)block + sizeof(MemoryBlock); \
                } else { \
                    (g)->m_pool.m_len = max; \
                    MemoryBlock* block = (MemoryBlock*)malloc(max + sizeof(MemoryBlock)); \
                    block->next = (g)->m_pool.blocks; \
                    (g)->m_pool.blocks = block; \
                    (g)->m_pool.m_buf = (char*)block + sizeof(MemoryBlock); \
                    zNodeMem = (g)->m_pool.m_buf; \
                    (g)->m_pool.m_buf += sizeof(TNode); \
                    (g)->m_pool.m_len -= sizeof(TNode); \
                } \
            } else { \
                zNodeMem = (g)->m_pool.m_buf; \
                (g)->m_pool.m_buf += sizeof(TNode); \
                (g)->m_pool.m_len -= sizeof(TNode); \
            } \
            (g)->m_nodes[z] = (TNode*)zNodeMem; \
            (g)->m_nodes[z]->m_EdgeLst = NULL; \
            (g)->m_nodes[z]->m_id = z; \
            (g)->m_nodes[z]->m_index = (g)->m_NodeCount; \
            ++(g)->m_NodeCount; \
        } \
        zNode = (g)->m_nodes[z]; \
    } \
    \
    /* AddEdge1(g, aNode, zNode) 展开，包括PopFromMemoryPool逻辑 */ \
    /* PopFromMemoryPool(&(g)->m_pool, sizeof(TEdge)) 展开 */ \
    char* edgeMem; \
    if (sizeof(TEdge) > (g)->m_pool.m_len) { \
        if(sizeof(TEdge) >= max){ \
            MemoryBlock* block = (MemoryBlock*)malloc(sizeof(TEdge) + sizeof(MemoryBlock)); \
            block->next = (g)->m_pool.blocks; \
            (g)->m_pool.blocks = block; \
            edgeMem = (char*)block + sizeof(MemoryBlock); \
        } else { \
            (g)->m_pool.m_len = max; \
            MemoryBlock* block = (MemoryBlock*)malloc(max + sizeof(MemoryBlock)); \
            block->next = (g)->m_pool.blocks; \
            (g)->m_pool.blocks = block; \
            (g)->m_pool.m_buf = (char*)block + sizeof(MemoryBlock); \
            edgeMem = (g)->m_pool.m_buf; \
            (g)->m_pool.m_buf += sizeof(TEdge); \
            (g)->m_pool.m_len -= sizeof(TEdge); \
        } \
    } else { \
        edgeMem = (g)->m_pool.m_buf; \
        (g)->m_pool.m_buf += sizeof(TEdge); \
        (g)->m_pool.m_len -= sizeof(TEdge); \
    } \
    TEdge* edge = (TEdge*)edgeMem; \
    edge->m_zNode = zNode; \
    edge->m_next = aNode->m_EdgeLst; \
    aNode->m_EdgeLst = edge; \
} while(0)
