#include "TDijkstra.h"

int main() {
	TDijkstra* g = createDijkstra();
	unsigned a = 0;
	unsigned b = 0;
	for (unsigned i = 0; i < 10000; ++i) {
		for (unsigned j = 0; j < 10000; ++j) {
			a = i * 10000 + j;
			if (j > 0) {
				b = i * 10000 + j-1;
				AddEdge(g, a, b);
			}
			if (j < 9999) {
				b = i * 10000 + j + 1;
				AddEdge(g, a, b);
			}
			if (i > 0) {
				b = (i-1) * 10000 + j ;
				AddEdge(g, a, b);
			}
			if (i < 9999) {
				b = (i + 1) * 10000 + j;
				AddEdge(g, a, b);
			}
		}
	}
	unsigned ret[100000];
	int result = spf(g, 200200, 900900, ret, 100000);

	// 释放图占用的内存
	destroyDijkstra(g);

	return 0;
}