#include <stdio.h>
#include "../include/filter.h"

// GrayScale
void grayscale(const mshm *rgb_shm. mshm *gray_shm){
    const Pixel * restrict rgb = (const Pixel *)rgb_shm->data;
    uint8_t * restrict gray = (uint8_t *)gray_shm->data:

    int pixel_ges = gray_shm->size;


    for(int x = 0; x < pixel_ges; x++){
        gray[x] = (uint8_t)((rgb.r[x] * 77 + rgb.g[x] * 150 + rgb.b[x] * 29) >> 8); // Bitshiften um keine Floats zu benutzen.
    }
}
// Werte von https://brandonrohrer.com/convert_rgb_to_grayscale.html

// BLUR

void blur_hor(const uint8_t *gray_shm, uint8_t *tmp_shm, int width, int start_row, int num_rows, int radius){
    for (int y = start_row; y < start_row + num_rows; y++){
        for(int x = 0; x < width; x++){
            int sum = 0;
            int count = 0;

            for (int kx = -radius; kx <= radius; kx++){
                int neighbor_x = x +kx;

                if (neighbor_x >= 0 && neighbor_x < width){
                    sum += gray_shm[y*width+neighbor_x];
                    count++;
                }
            }
            tmp_shm[y*width+x] = (uint8_t)(sum/count);
        }
    }
}

void blur_ver(const uint8_t *tmp_shm, uint8_t *blur_shm, int width, int height, int start_row, int num_rows, int radius){
    for (int y = start_row; y < start_row+ num_rows; y++){
        for (int x = 0; x < width; x++){
            int sum = 0;
            int count = 0;       
            
            for (int ky = -radius; ky <= radius; ky++){
                int neighbor_y = y + ky;

                if (neighbor_y >=0 && neighbor_y < height){
                    sum += tmp_shm[neighbor_y*width +x];
                    count++;
                }
            }
            blur_shm[y*width +x] = (uint8_t) (sum/count);
        }
    }
}




// SUB/DODGE

void sub(const * mshm gray_shm, const * mshm blur_shm, mshm *sub_shm){
    const uint8_t * restrict gray = (const uint8_t *)gray_shm->data;
    const uint8_t * restrict blur = (const uint8_t *)blur_shm->data;
    uint8_t * restrict sub     = (uint8_t *)sub_shm->data;


    int pixel_ges = sub_shm->size;

    for(int x = 0; x < pixel_ges; x++){
        int diff = (int)gray[x]- (int)blur[x];
        sub[x] = (uint8_t)(diff & ~(diff >> 31)); // Zum schneller machen statt If-Abfrage
    }                                               // wenn blur größer wird diff negativ also 0
}                                                       // Oberstes Bit also 32 ist 1 bei 0
    