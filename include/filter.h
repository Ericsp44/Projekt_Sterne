#ifndef FILTER_H
#define FILTER_H

#include <stdint.h>
#include "shm.h"
#include "filter.h"

#pragma pack(push, 1)
typedef struct {
    uint8_t b;
    uint8_t g;
    uint8_t r;
} Pixel;
#pragma pack(pop)
// Ziel dass nur das SharedMem uebergeben wird.

void grayscale(const mshm *in_rgb, mshm *out_gray);

void blur_hor(const uint8_t *gray_shm, uint8_t *tmp_shm, int width, int start_row, int num_rows, int radius);
void blur_ver(const uint8_t *tmp_shm, uint8_t *blur_shm, int width, int height, int start_row, int num_rows, int radius);

void sub(const mshm *in_gray, const mshm *in_blur, mshm *out_sub);

#endif