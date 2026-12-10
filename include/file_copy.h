#pragma once

#include "shm.h"
#include <stdint.h>


typedef struct __attribute__((packed)){
    u_int16_t bfType;
    u_int32_t bfSize;
    u_int16_t bfReserved1;
    u_int16_t bfReserved2;
    u_int32_t bfOffBits;
} t_bmp_header;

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
} t_bmp_infoheader;

typedef struct {
    FILE* fptr;
    t_bmp_header* header;
    t_bmp_infoheader* info_header;
    void* data;
} t_image;


void writeFileToSHM(mshm* shared_memory, t_image* image);
void writeSHMToFile(t_image* image, mshm* shared_memory, const char* filename);

void writeImageHeader(t_image* image);
void printHeaderInfo(t_image* image);