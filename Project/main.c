#include "TDijkstra.h"
#include <stdio.h>

int main() {
	printf("正在构建图...\n");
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
	printf("图构建完成，共添加了大量节点和边\n");

	unsigned ret[100000];
	printf("正在计算从节点200200到节点900900的最短路径...\n");
	int distance = spf(g, 200200, 900900, ret, 100000);

	if (distance != -1) {
		printf("找到最短路径！\n");
		printf("最短距离: %d\n", distance);

		// 计算路径长度
		int path_length = 0;
		for (int i = 0; i < 100000 && ret[i] != 0; i++) {
			path_length++;
			if (ret[i] == 900900) break; // 找到目标节点就停止计数
		}

		printf("路径长度: %d\n", path_length);
		printf("路径: ");

		// 打印路径（为避免输出过长，只打印前20个和后20个节点）
		if (path_length <= 40) {
			for (int i = 0; i < path_length; i++) {
				printf("%u", ret[i]);
				if (i < path_length - 1) printf(" -> ");
			}
		} else {
			// 只打印前10个和后10个节点，中间用省略号表示
			for (int i = 0; i < 10; i++) {
				printf("%u -> ", ret[i]);
			}
			printf("... -> ");
			for (int i = path_length - 10; i < path_length; i++) {
				printf("%u", ret[i]);
				if (i < path_length - 1) printf(" -> ");
			}
		}
		printf("\n");
	} else {
		printf("未找到从节点200200到节点900900的路径\n");
	}

	// 释放图占用的内存
	destroyDijkstra(g);

	printf("程序执行完成\n");
	return 0;
}