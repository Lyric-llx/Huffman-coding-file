#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 256
#define MAX_CODE_LEN 32

// 霍夫曼树节点
typedef struct Node {
    unsigned char ch;
    int freq;
    struct Node *left, *right;
} Node;

// 霍夫曼码表
typedef struct {
    unsigned char ch;
    int len;
    unsigned int code;
} HuffCode;

// 统计频率
void countFreq(FILE *fp, int freq[]);
// 创建霍夫曼树
Node* createHuffmanTree(int freq[]);
// 生成编码表
void buildCodeTable(Node *root, HuffCode table[]);
// 压缩单文件
int compressFile(const char *inPath, const char *outPath);
// 解压单文件
int decompressFile(const char *inPath, const char *outPath);

#endif