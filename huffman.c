#include "huffman.h"

// 新建节点
static Node* newNode(unsigned char ch, int freq) {
    Node *n = (Node*)malloc(sizeof(Node));
    n->ch = ch;
    n->freq = freq;
    n->left = n->right = NULL;
    return n;
}

// 统计字节频率
void countFreq(FILE *fp, int freq[]) {
    memset(freq, 0, sizeof(int)*MAX_CHAR);
    int c;
    while ((c = fgetc(fp)) != EOF) {
        freq[(unsigned char)c]++;
    }
    rewind(fp);
}

// 创建霍夫曼树（最小堆简化版）
Node* createHuffmanTree(int freq[]) {
    Node *nodes[MAX_CHAR];
    int cnt = 0;
    for (int i = 0; i < MAX_CHAR; i++) {
        if (freq[i] > 0)
            nodes[cnt++] = newNode(i, freq[i]);
    }
    if (cnt == 0) return NULL;

    while (cnt > 1) {
        // 找两个最小
        int m1 = 0, m2 = 1;
        if (nodes[m1]->freq > nodes[m2]->freq) { int t = m1; m1 = m2; m2 = t; }
        for (int i = 2; i < cnt; i++) {
            if (nodes[i]->freq < nodes[m1]->freq) {
                m2 = m1;
                m1 = i;
            } else if (nodes[i]->freq < nodes[m2]->freq) {
                m2 = i;
            }
        }
        // 合并
        Node *p = newNode(0, nodes[m1]->freq + nodes[m2]->freq);
        p->left = nodes[m1];
        p->right = nodes[m2];
        // 移除两个最小，尾部前移
        nodes[m1] = p;
        nodes[m2] = nodes[--cnt];
    }
    return nodes[0];
}

// 递归生成编码表
static void traverse(Node *root, HuffCode table[], unsigned int code, int len) {
    if (!root) return;
    if (!root->left && !root->right) {
        table[root->ch].ch = root->ch;
        table[root->ch].len = len;
        table[root->ch].code = code;
        return;
    }
    traverse(root->left, table, code << 1, len + 1);
    traverse(root->right, table, (code << 1) | 1, len + 1);
}

void buildCodeTable(Node *root, HuffCode table[]) {
    memset(table, 0, sizeof(HuffCode)*MAX_CHAR);
    traverse(root, table, 0, 0);
}

// 写码表到压缩文件头
static void writeHeader(FILE *fp, int freq[]) {
    fwrite(freq, sizeof(int), MAX_CHAR, fp);
}

// 读码表
static void readHeader(FILE *fp, int freq[]) {
    fread(freq, sizeof(int), MAX_CHAR, fp);
}

// 压缩
int compressFile(const char *inPath, const char *outPath) {
    FILE *in = fopen(inPath, "rb");
    if (!in) return -1;
    FILE *out = fopen(outPath, "wb");
    if (!out) { fclose(in); return -1; }

    int freq[MAX_CHAR];
    countFreq(in, freq);
    writeHeader(out, freq);

    Node *root = createHuffmanTree(freq);
    HuffCode table[MAX_CHAR];
    buildCodeTable(root, table);

    unsigned char buf = 0;
    int bitCnt = 0;
    int c;
    while ((c = fgetc(in)) != EOF) {
        HuffCode *hc = &table[(unsigned char)c];
        for (int i = hc->len - 1; i >= 0; i--) {
            buf <<= 1;
            buf |= (hc->code >> i) & 1;
            bitCnt++;
            if (bitCnt == 8) {
                fputc(buf, out);
                buf = 0;
                bitCnt = 0;
            }
        }
    }
    // 补零
    if (bitCnt > 0) {
        buf <<= (8 - bitCnt);
        fputc(buf, out);
    }

    fclose(in);
    fclose(out);
    return 0;
}

// 解压
int decompressFile(const char *inPath, const char *outPath) {
    FILE *in = fopen(inPath, "rb");
    if (!in) return -1;
    FILE *out = fopen(outPath, "wb");
    if (!out) { fclose(in); return -1; }

    int freq[MAX_CHAR];
    readHeader(in, freq);
    Node *root = createHuffmanTree(freq);
    if (!root) { fclose(in); fclose(out); return 0; }

    Node *p = root;
    int c;
    while ((c = fgetc(in)) != EOF) {
        for (int i = 7; i >= 0; i--) {
            int bit = (c >> i) & 1;
            if (bit == 0) p = p->left;
            else p = p->right;
            if (!p->left && !p->right) {
                fputc(p->ch, out);
                p = root;
            }
        }
    }

    fclose(in);
    fclose(out);
    return 0;
}