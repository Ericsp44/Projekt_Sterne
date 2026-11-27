#include <stdio.h>

typedef struct {
    uint8_t b; 
    uint8_t g; 
    uint8_t r; 
} Pixel;

// GrayScale

void grayscale(const Pixel *rgb_shm, uint8_t *gray_shm, int width, int start_row, int num_rows) {
    for(int y = start_row; y < start_row + num_rows; y++){
        for(int x = 0; x < width; x++){
            int idx = y * width + x;        //Liegt ja als Langes Array also 1D im Speicher
            Pixel p = rgb_shm[idx];

            gray_shm[idx] = (unit8_t)(p.r *0.299 + p.g *0.587 + p.b *0.114); // Werte von https://brandonrohrer.com/convert_rgb_to_grayscale.html
        }
    }
}

// BLUR

// SUB/DODGE
    