#include <stdio.h>
#include "../include/filter.h"

// GrayScale
void grayscale(const Pixel *rgb_shm, uint8_t *gray_shm, int width, int start_row, int num_rows) {
    for(int y = start_row; y < start_row + num_rows; y++){
        for(int x = 0; x < width; x++){
            int idx = y * width + x;        //Liegt ja als Langes Array also 1D im Speicher
            Pixel p = rgb_shm[idx];

            gray_shm[idx] = (uint8_t)(p.r *0.299 + p.g *0.587 + p.b *0.114); // Werte von https://brandonrohrer.com/convert_rgb_to_grayscale.html
        }
    }
}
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

void sub(const uint8_t *gray_shm, const uint8_t *blur_shm, uint8_t *sub_shm, int width, int start_row, int num_rows) {
    for (int y = start_row; y < start_row + num_rows; y++) {
        for (int x = 0; x < width; x++) {
            int idx = y * width + x;

            int diff = (int)gray_shm[idx] - (int)blur_shm[idx];

            sub_shm[idx] = (diff > 0) ? (uint8_t)diff : 0; // Negative Werte auf 0 setzen
        }
    }
}
    