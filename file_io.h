#ifndef FILE_IO_H
#define FILE_IO_H

#include <stdio.h>
#include <windows.h>

#define MAX_FILES 10
#define FILENAME_MAX_LEN 512

void createPath(const char *path);

int compressMultiFile(int n, char files[][512], const char *outPath, long *originalTotal, long *compressedTotal);
int decompressMultiFile(const char *inPath, const char *outDir);

#endif