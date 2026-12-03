#pragma once

#include "shm.h"
#include <stdint.h>


typedef struct __attribute__((packed)){
    u_int16_t bfType;
    u_int32_t bfSize;
    u_int16_t bfReserved1;
    u_int16_t bfReserved2;
    u_int32_t bfOffBits;
} bmp_header;

typedef struct __attribute__((packed)){
    u_int32_t biSize;
    int32_t biWidth;
    int32_t biHeight;
    u_int16_t biPlanes;
    u_int16_t biBitCount;
    u_int32_t biCompression;
    u_int32_t biSizeImage;
    u_int32_t biXPelsPerMeter;
    u_int32_t biYPelsPerMeter;
    u_int32_t biClrUsed;
    u_int32_t biClrImportant;
} bmp_infoheader;

typedef struct __attribute__((packed)){
    uint32_t colorSize;
} additional_info;

void file_to_shm(const char* file, mshm* shared_memory, u_int32_t pixelOffset);
void file_to_struct(const char* filename, bmp_header* header, bmp_infoheader* info_header, additional_info* add_info);
void printStructInfo(const bmp_header *header, const bmp_infoheader *info_header);