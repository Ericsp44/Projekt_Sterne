#ifndef FILTER_H
#define FILTER_H

#include <stdint.h>
#include "shm.h"

#pragma pack(push, 1)
typedef struct {
    uint8_t b;
    uint8_t g;
    uint8_t r;
} Pixel;
#pragma pack(pop)

void grayscale(const mshm *rgb_shm, const mshm *gray_shm, int width, int start_row, int num_rows);

void blur_hor(const mshm *gray_shm, mshm *tmp_shm, int width, int start_row, int num_rows, int radius);
void blur_ver(const mshm *tmp_shm, mshm *blur_shm, int width, int height, int start_row, int num_rows, int radius);

void sub(const mshm* gray_shm, const mshm* blur_shm, mshm* sub_shm);

#endif