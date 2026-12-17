#include <stdio.h>
#include <stdlib.h>
#include "include/readShaderFile.h"

char* readShaderFile(const char* filePath) {
    FILE* file = fopen(filePath, "rb");
    if (!file) {
        printf("Failed to open shader file: %s\n", filePath);
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long length = ftell(file);
    rewind(file);

    char* buffer = (char*)malloc(length + 1);
    if (!buffer) {
        fclose(file);
        return NULL;
    }

    fread(buffer, 1, length, file);
    buffer[length] = '\0';

    fclose(file);
    return buffer;
}