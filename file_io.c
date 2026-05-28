#include "file_io.h"
#include "huffman.h"
#include <sys/stat.h>
#include <stdio.h>
#include <windows.h>

void createPath(const char *path)
{
    char temp[512];
    strcpy(temp, path);
    for (int i = 0; temp[i] != '\0'; i++)
    {
        if (temp[i] == '\\' || temp[i] == '/')
        {
            char back = temp[i];
            temp[i] = '\0';
            CreateDirectoryA(temp, NULL);
            temp[i] = back;
        }
    }
}

char* getFileName(char *path)
{
    char *p = strrchr(path, '\\');
    if (p) return p + 1;
    p = strrchr(path, '/');
    if (p) return p + 1;
    return path;
}

int compressMultiFile(int n, char files[][512], const char *outPath, long *originalTotal, long *compressedTotal)
{
    *originalTotal = 0;
    *compressedTotal = 0;

    FILE *out = fopen(outPath, "wb");
    if (!out) return -1;

    fwrite(&n, sizeof(int), 1, out);

    for (int i = 0; i < n; i++)
    {
        char temp[256] = "~tmp_huff_.huf";
        compressFile(files[i], temp);

        struct stat st;
        stat(files[i], &st);
        *originalTotal += st.st_size;
        stat(temp, &st);
        *compressedTotal += st.st_size;

        FILE *tf = fopen(temp, "rb");
        fseek(tf, 0, SEEK_END);
        int sz = ftell(tf);
        rewind(tf);

        char name[512];
        strcpy(name, getFileName(files[i]));
        fwrite(name, 1, 512, out);

        fwrite(&sz, sizeof(int), 1, out);

        unsigned char buf[4096];
        int r;
        while ((r = fread(buf, 1, sizeof(buf), tf)) > 0)
        {
            fwrite(buf, 1, r, out);
        }

        fclose(tf);
        remove(temp);
    }

    fclose(out);
    return 0;
}

int decompressMultiFile(const char *inPath, const char *outDir)
{
    FILE *in = fopen(inPath, "rb");
    if (!in) return -1;

    CreateDirectoryA(outDir, NULL);

    int n;
    fread(&n, sizeof(int), 1, in);

    for (int i = 0; i < n; i++)
    {
        char fileName[512] = {0};
        fread(fileName, 1, 512, in);

        int sz;
        fread(&sz, sizeof(int), 1, in);

        char fullOutPath[1024];
        snprintf(fullOutPath, sizeof(fullOutPath), "%s\\%s", outDir, fileName);

        char temp[256] = "~tmp_out_.huf";
        FILE *tf = fopen(temp, "wb");

        unsigned char buf[4096];
        int remain = sz;
        while (remain > 0)
        {
            int r = fread(buf, 1, (remain < sizeof(buf)) ? remain : sizeof(buf), in);
            fwrite(buf, 1, r, tf);
            remain -= r;
        }
        fclose(tf);

        decompressFile(temp, fullOutPath);
        remove(temp);
    }

    fclose(in);
    return 0;
}