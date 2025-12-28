#include "TDijkstra.h"
#include <stdio.h>
#include <time.h>

int main() {
	clock_t start_time, end_time;
	double total_time;

	printf("正在构建图...\n");
	start_time = clock();

    TDijkstra graph;
	TDijkstra* g = &graph;
	createDijkstra(g);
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

	end_time = clock();
	double graph_build_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
	printf("图构建完成，共添加了大量节点和边\n");
	printf("图构建耗时: %.2f 秒\n", graph_build_time);

	unsigned ret[100000];
	printf("正在计算从节点200200到节点900900的最短路径...\n");
	start_time = clock();

	int distance = spf(g, 200200, 900900, ret, 100000);

	end_time = clock();
	double path_calc_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
	printf("路径计算耗时: %.2f 秒\n", path_calc_time);

	if (distance != -1) {
		for (int i = 0; i < distance; i++) {
			printf("%u", ret[i]);
			if (i < distance - 1) printf(" -> ");
		}
		printf("\n");
	} else {
		printf("未找到从节点200200到节点900900的路径\n");
	}

	// 释放图占用的内存
	start_time = clock();
	destroyDijkstra(g);
	end_time = clock();
	double cleanup_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
	printf("内存清理耗时: %.2f 秒\n", cleanup_time);

	total_time = graph_build_time + path_calc_time + cleanup_time;
	printf("程序总执行时间: %.2f 秒\n", total_time);

	return 0;
}