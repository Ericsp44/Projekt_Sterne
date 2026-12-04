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
// Ziel dass nur das SharedMem uebergeben wird.

void grayscale(mshm *rgb_shm, mshm *gray_shm);

void blur_hor(const uint8_t *gray_shm, uint8_t *tmp_shm, int width, int start_row, int num_rows, int radius);
void blur_ver(const uint8_t *tmp_shm, uint8_t *blur_shm, int width, int height, int start_row, int num_rows, int radius);

void sub(const mshm* gray_shm, const mshm* blur_shm, mshm* sub_shm);

#endif