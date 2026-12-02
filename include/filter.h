#ifndef FILTER_H
#define FILTER_H

#include <stdint.h>

#pragma pack(push, 1)
typedef struct {
    uint8_t b;
    uint8_t g;
    uint8_t r;
} Pixel;
#pragma pack(pop)

void grayscale(const Pixel *rgb_shm, uint8_t *gray_shm, int width, int start_row, int num_rows);
void blur_hor(const uint8_t *gray_shm, uint8_t *tmp_shm, int width, int start_row, int num_rows, int radius);
void blur_ver(const uint8_t *tmp_shm, uint8_t *blur_shm, int width, int height, int start_row, int num_rows, int radius);
void sub(const uint8_t *gray_shm, const uint8_t *blur_shm, uint8_t *sub_shm, int width, int start_row, int num_rows);

#endif