#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <windows.h>
#include "huffman.h"
#include "file_io.h"

void showHelp() {
    printf("Huffman CLI Tool (zip style)\n\n");
    printf("Usage:\n");
    printf("  huffman c <infile> <out.huf>                 - Compress single file\n");
    printf("  huffman d <in.huf> <outfile>                 - Decompress single file\n");
    printf("  huffman m <file1> [file2]... <out.pack>      - Compress multiple files (manual + wildcard)\n");
    printf("  huffman x <in.pack> <outdir>                 - Extract package to directory\n");
    printf("  huffman help                                 - Show help\n");
}

int getWildcardFiles(const char *wildStr, char fileList[][512]) {
    int fileCnt = 0;
    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(wildStr, &findData);

    if (hFind == INVALID_HANDLE_VALUE) return 0;
    do {
        if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            strcpy(fileList[fileCnt++], findData.cFileName);
            if (fileCnt >= 200) break;
        }
    } while (FindNextFileA(hFind, &findData));
    FindClose(hFind);
    return fileCnt;
}

int isWildCard(const char *s) {
    return strchr(s, '*') != NULL || strchr(s, '?') != NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        showHelp();
        return 0;
    }

    if (strcmp(argv[1], "help") == 0) {
        showHelp();
    }

    else if (strcmp(argv[1], "c") == 0 && argc == 4) {
        clock_t start = clock();
        int ret = compressFile(argv[2], argv[3]);

        if (ret == 0) {
            struct stat st;
            stat(argv[2], &st);
            long ori = st.st_size;
            stat(argv[3], &st);
            long cmp = st.st_size;
            double ratio = (cmp * 100.0) / ori;
            double time = (clock() - start) / 1000.0;

            printf("Compress OK!\n");
            printf("Original:    %ld bytes\n", ori);
            printf("Compressed:  %ld bytes\n", cmp);
            printf("Ratio:       %.2f%%\n", ratio);
            printf("Time:        %.3fs\n", time);
        } else {
            printf("Compress failed!\n");
        }
    }

    else if (strcmp(argv[1], "d") == 0 && argc == 4) {
        clock_t start = clock();
        int ret = decompressFile(argv[2], argv[3]);
        double time = (clock() - start) / 1000.0;

        if (ret == 0) {
            printf("Decompress OK! Time: %.3fs\n", time);
        } else {
            printf("Decompress failed!\n");
        }
    }

    else if (strcmp(argv[1], "m") == 0 && argc >= 4) {
        char fileList[200][512] = {0};
        int fileCnt = 0;
        char *outPack = argv[argc - 1];

        for (int i = 2; i < argc - 1; i++) {
            if (isWildCard(argv[i])) {
                int n = getWildcardFiles(argv[i], fileList + fileCnt);
                fileCnt += n;
            } else {
                strcpy(fileList[fileCnt], argv[i]);
                fileCnt++;
            }
        }

        if (fileCnt == 0) {
            printf("No valid files found!\n");
            return 0;
        }

        clock_t start = clock();
        long oriTotal = 0, cmpTotal = 0;
        compressMultiFile(fileCnt, fileList, outPack, &oriTotal, &cmpTotal);
        double time = (clock() - start) / 1000.0;
        double ratio = (cmpTotal * 100.0) / oriTotal;

        printf("Multi Compress OK!\n");
        printf("Files:       %d\n", fileCnt);
        printf("Original:    %ld bytes\n", oriTotal);
        printf("Compressed:  %ld bytes\n", cmpTotal);
        printf("Ratio:       %.2f%%\n", ratio);
        printf("Time:        %.3fs\n", time);
    }

    else if (strcmp(argv[1], "x") == 0 && argc == 4) {
        clock_t start = clock();
        decompressMultiFile(argv[2], argv[3]);
        double time = (clock() - start) / 1000.0;
        printf("Extract OK to [%s]! Time: %.3fs\n", argv[3], time);
    }

    else {
        printf("Invalid command!\n");
        showHelp();
    }

    return 0;
}