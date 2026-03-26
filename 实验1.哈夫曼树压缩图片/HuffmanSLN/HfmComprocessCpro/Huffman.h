#pragma once

typedef struct
{
	int weight;	// 权值
	int parent;	// 双亲
	int lchild;	// 左孩子
	int rchild;	// 右孩子	

}HTNode, * HuffmanTree;

typedef char** HuffmanCode;

int CreateHuffmanTree(HuffmanTree pHT, int weight[], int n);
int CreateHuffmanCode(HuffmanCode& pHC, HuffmanTree& pHT);
int CreateHuffmanTree2(HuffmanTree& pHT, int w[], int n);
int Select(HuffmanTree& pHT, int i, int& s1, int& s2);
int TestHufTree(HuffmanTree pHT);
void TestHufCode(int root, HuffmanTree& pHT, HuffmanCode& pHC);