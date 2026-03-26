#pragma once
#include "Huffman.h"
#include "Compress.h"
int Decompress(const char* pCompressedFilename);
int ReadHead(const char* pCompressedFilename, HEAD& sHead);