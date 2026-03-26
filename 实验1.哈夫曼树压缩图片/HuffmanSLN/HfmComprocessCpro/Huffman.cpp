#define _CRT_SECURE_NO_WARNINGS
#include"Huffman.h"
#include<iostream>
#include<malloc.h>
using namespace std;

int CreateHuffmanTree(HuffmanTree pHT, int weight[], int n) {
	int s1, s2, i;
	int m = 2 * n - 1; // 哈夫曼树的节点总数
	for (i = 1; i <= n; i++) {
		pHT[i].weight = weight[i-1];
		pHT[i].parent = 0;
		pHT[i].lchild = 0;
		pHT[i].rchild = 0;
	}
	for (i = n + 1; i <= m; i++) {
		pHT[i].weight = 0;
		pHT[i].parent = 0;	
		pHT[i].lchild = 0;
		pHT[i].rchild = 0;
	}
	for (i = n + 1; i <= m; i++) {
		Select(pHT, i - 1, s1, s2);
		pHT[s1].parent = i;
		pHT[s2].parent = i;

		pHT[i].lchild = s1;
		pHT[i].rchild = s2;

		pHT[i].weight = pHT[s1].weight + pHT[s2].weight;
	}

	return 1;

}
int CreateHuffmanTree2(HuffmanTree& pHT, int w[], int n) {
	int i, m;
	int s1, s2;
	if (n <= 1) return 0;
	m = 2 * n - 1;
	pHT = (HuffmanTree)malloc((m + 1) * sizeof(HTNode));
	if (!pHT) return 0;
	// 1..n 赋初值，w 下标应为 [0..n-1]
	for (i = 1; i <= n; i++) {
		pHT[i].weight = w[i - 1];
		pHT[i].parent = 0;
		pHT[i].lchild = 0;
		pHT[i].rchild = 0;
	}
	// 初始化 n+1 .. m
	for (i = n + 1; i <= m; i++) {
		pHT[i].weight = 0;
		pHT[i].parent = 0;
		pHT[i].lchild = 0;
		pHT[i].rchild = 0;
	}
	// 与 CreateHuffmanTree 一致，从 n+1..m 构建内部结点
	for (i = n + 1; i <= m; i++) {
		if (!Select(pHT, i - 1, s1, s2)) return 0;
		pHT[s1].parent = i;
		pHT[s2].parent = i;
		pHT[i].lchild = s1;
		pHT[i].rchild = s2;
		pHT[i].weight = pHT[s1].weight + pHT[s2].weight;
	}
	return 1;
}

int Select(HuffmanTree& pHT, int nSize, int& s1, int& s2) {
	// 在 [1..nSize] 范围内选择两个 parent==0 且 weight 最小的结点
	int min1 = 0x7FFFFFFF, min2 = 0x7FFFFFFF;
	s1 = s2 = 0;
	for (int j = 1; j <= nSize; j++) {
		if (pHT[j].parent == 0) {
			if (pHT[j].weight < min1) {
				min2 = min1; s2 = s1;
				min1 = pHT[j].weight; s1 = j;
			} else if (pHT[j].weight < min2) {
				min2 = pHT[j].weight; s2 = j;
			}
		}
	}
	return (s1 != 0 && s2 != 0) ? 1 : 0;
}

//生成哈夫曼编码
int CreateHuffmanCode(HuffmanCode& pHC, HuffmanTree& pHT) {
	char cd[256] = { '\0' };
	int cdlen = 0;
	for (int i = 1; i < 512; i++) {
		pHT[i].weight = 0;
	}
	int p = 511;
	while (p != 0) {
		//向左
		if (pHT[p].weight == 0) {
			pHT[p].weight = 1;
			if (pHT[p].lchild != 0) {
				p = pHT[p].lchild;
				cd[cdlen++] = '0';
			}
			//登记叶子节点的字符的编码
			else if (pHT[p].rchild == 0) {
				pHC[p] = (char*)malloc((cdlen + 1) * sizeof(char));
				cd[cdlen] = '\0';
				strcpy(pHC[p], cd);//复制编码
			}
		}
		//向右
		else if (pHT[p].weight == 1) {
			pHT[p].weight = 2;
			//右孩子为叶子节点
			if (pHT[p].rchild != 0) {
				p = pHT[p].rchild;
				cd[cdlen++] = '1';
			}
		}
		//退回父节点，编码长度减一
		else {
			pHT[p].weight = 0;
			p = pHT[p].parent;
			cdlen--;
		}
	}
	return 1;

}


int TestHufTree(HuffmanTree pHT) {
	cout << "Byte\t\tWeight\tParent\tLchild\tRchild\n";
	for (int i = 1; i < 512; i++) {
		if (i <= 99) {
			cout << "pHT[" << i << "]\t\t" << pHT[i].weight << "\t" << pHT[i].parent << "\t" << pHT[i].lchild << "\t" << pHT[i].rchild << endl;
		}
		else {
			cout << "pHT[" << i << "]\t" << pHT[i].weight << "\t" << pHT[i].parent << "\t" << pHT[i].lchild << "\t" << pHT[i].rchild << endl;
		}

	}
	return 1;
}

void TestHufCode(int root, HuffmanTree& pHT, HuffmanCode& pHC) {
	if (root <= 1) return;

	if (pHT[root].lchild == 0 && pHT[root].rchild == 0){
		printf("0x%02X %s\n", root - 1, pHC[root - 1]);
	}
	if (pHT[root].lchild) {//访问左孩子	
		TestHufCode(pHT[root].lchild, pHT, pHC);
	}
	if (pHT[root].rchild) {//访问右孩子
	
		TestHufCode(pHT[root].rchild, pHT, pHC);
	}
}