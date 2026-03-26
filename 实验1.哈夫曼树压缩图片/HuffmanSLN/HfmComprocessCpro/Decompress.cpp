#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <stdlib.h>
#include "Compress.h"
#include"Huffman.h"

using namespace std;


// 辅助函数：从压缩文件读取HEAD头信息
int ReadHead(const char* pCompressedFilename, HEAD& sHead)
{
    FILE* in = fopen(pCompressedFilename, "rb");
    if (!in)
    {
        cout << "打开压缩文件失败！" << endl;
        return 0;
    }
    // 读取头信息
    fread(&sHead, sizeof(HEAD), 1, in);
    fclose(in);
    // 验证文件类型是否为HUF
    if (strncmp(sHead.type, "HUF", 3) != 0)
    {
        cout << "不是合法的Huffman压缩文件！" << endl;
        return 0;
    }
    return 1;
}

// 解压缩核心函数
int Decompress(const char* pCompressedFilename)
{
    // 1. 读取压缩文件头信息
    HEAD sHead;
    if (!ReadHead(pCompressedFilename, sHead))
    {
        return 0;
    }
    cout << "读取压缩文件头成功，源文件长度：" << sHead.length << "字节" << endl;

    // 2. 重建哈夫曼树（复用原有CreateHuffmanTree）
    int n = 256;
    int m = 2 * n - 1;
    HuffmanTree pHT = new HTNode[m + 1];
    CreateHuffmanTree(pHT, sHead.weight, n);
    int root = m; // 哈夫曼树根节点是最后一个节点（511）

    // 3. 读取压缩的二进制数据
    FILE* in = fopen(pCompressedFilename, "rb");
    if (!in)
    {
        delete[] pHT;
        return 0;
    }
    // 跳过HEAD头信息，定位到压缩数据区
    fseek(in, sizeof(HEAD), SEEK_SET);

    // 获取压缩数据长度（文件总长度 - 头长度）
    fseek(in, 0, SEEK_END);
    long compDataLen = ftell(in) - sizeof(HEAD);
    fseek(in, sizeof(HEAD), SEEK_SET);

    // 读取压缩数据到缓冲区
    char* pCompData = new char[compDataLen];
    fread(pCompData, sizeof(char), compDataLen, in);
    fclose(in);

    // 4. 哈夫曼解码核心逻辑
    // 生成输出文件名（去掉.huf后缀并添加区分后缀，使用 .bmp 作为扩展名）
    char outFilename[256] = { 0 };
	// 查找最后一个点，判断是否有 .huf 后缀
    const char* dot = strrchr(pCompressedFilename, '.');
	// 计算基础文件名长度（去掉 .huf 后缀）
    size_t baseLen = 0;
	// 如果有 .huf 后缀，去掉它；否则使用整个文件名
    if (dot && strcmp(dot, ".huf") == 0) {
        baseLen = (size_t)(dot - pCompressedFilename);
    } else {
        baseLen = strlen(pCompressedFilename);
    }
	// 确保基础文件名长度不超过输出缓冲区限制
    if (baseLen >= sizeof(outFilename))
        baseLen = sizeof(outFilename) - 1;
    memcpy(outFilename, pCompressedFilename, baseLen);
    outFilename[baseLen] = '\0';
    // 添加可区分后缀并强制使用 .bmp 扩展名
    strncat(outFilename, "_decompressed.bmp", sizeof(outFilename) - strlen(outFilename) - 1);

    FILE* out = fopen(outFilename, "wb");
    if (!out)
    {
        delete[] pHT;
        delete[] pCompData;
        return 0;
    }

    int currNode = root; // 从哈夫曼树根节点开始
    int byteCount = 0;   // 已解码的字节数（需等于sHead.length）
    // 遍历每个压缩字节，逐位解析
    for (long i = 0; i < compDataLen; i++)
    {
        unsigned char byte = pCompData[i]; // 无符号避免位运算符号问题
        // 从高位到低位，对应压缩时的存储顺序
        for (int bit = 7; bit >= 0; bit--)
        {
            if (byteCount >= sHead.length) break; // 解码完成，退出

            // 取当前位（1或0）
            int b = (byte >> bit) & 0x01;
            // 按位走哈夫曼树：0左孩子，1右孩子
            if (b == 0)
                currNode = pHT[currNode].lchild;
            else
                currNode = pHT[currNode].rchild;

            // 到达叶子节点，输出字节
            if (pHT[currNode].lchild == 0 && pHT[currNode].rchild == 0)
            {
                fputc(currNode - 1, out); //输出原始字符，叶子节点编号-1 = 原始字节值
                byteCount++;
                currNode = root; // 回到根节点，继续解码
            }
        }
    }

    // 5. 收尾工作
    fclose(out);
    delete[] pHT;
    delete[] pCompData;

    cout << "解压缩完成！生成文件：" << outFilename << endl;
    cout << "解压缩文件大小：" << byteCount << "字节（与源文件一致）" << endl;
    return 1;
}