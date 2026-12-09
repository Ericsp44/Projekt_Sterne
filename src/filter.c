#include "filter.h"


// GrayScale
void grayscale(const mshm *rgb_shm, const mshm *gray_shm, int width, int start_row, int num_rows) {
    const uint8_t * restrict rgb = (const uint8_t *)rgb_shm->data;
    uint8_t * restrict gray      = (uint8_t *)gray_shm->data;

    int stride = (width * 3 + 3) & ~3; // Rundet (width * 3) automatisch auf das nächste Vielfache von 4 auf

    for (int y = start_row; y < start_row + num_rows; y++) {
        const uint8_t * restrict r = rgb + (size_t)y * stride;
        uint8_t * restrict g       = gray + (size_t)y * width;

        for (int x = 0; x < width; x++, r += 3) {
            g[x] = (uint8_t)((r[2] * 77 + r[1] * 150 + r[0] * 29) >> 8);
        }
    }
}
// Werte von https://brandonrohrer.com/convert_rgb_to_grayscale.html

// BLUR

void blur_hor(const mshm *gray_shm, mshm *tmp_shm, int width, int start_row, int num_rows, int radius) {
    const uint8_t * restrict gray = (const uint8_t *)gray_shm->data;
    uint8_t * restrict tmp        = (uint8_t *)tmp_shm->data;

    for (int y = start_row; y < start_row + num_rows; y++) {
        const uint8_t * restrict g_row = gray + (size_t)y * width;
        uint8_t * restrict t_row       = tmp  + (size_t)y * width;

        for (int x = 0; x < width; x++) {
            int sum   = 0;
            int count = 0;

            for (int kx = -radius; kx <= radius; kx++) {
                int neighbor_x = x + kx;

                if (neighbor_x >= 0 && neighbor_x < width) {
                    sum += g_row[neighbor_x];
                    count++;
                }
            }
            t_row[x] = (uint8_t)(sum / count);
        }
    }
}

void blur_ver(const mshm *tmp_shm, mshm *blur_shm, int width, int height, int start_row, int num_rows, int radius) {
    const uint8_t * restrict tmp = (const uint8_t *)tmp_shm->data;
    uint8_t * restrict blur      = (uint8_t *)blur_shm->data;

    for (int y = start_row; y < start_row + num_rows; y++) {
        uint8_t * restrict b_row = blur + (size_t)y * width;

        for (int x = 0; x < width; x++) {
            int sum   = 0;
            int count = 0;

            for (int ky = -radius; ky <= radius; ky++) {
                int neighbor_y = y + ky;

                if (neighbor_y >= 0 && neighbor_y < height) {
                    sum += tmp[(size_t)neighbor_y * width + x];
                    count++;
                }
            }
            b_row[x] = (uint8_t)(sum / count);
        }
    }
}




// SUB/DODGE

void sub(const mshm* gray_shm, const mshm* blur_shm, mshm* sub_shm){
    const uint8_t * restrict gray = (const uint8_t *)gray_shm->data;
    const uint8_t * restrict blur = (const uint8_t *)blur_shm->data;
    uint8_t * restrict sub     = (uint8_t *)sub_shm->data;


    int pixel_ges = sub_shm->size;

    for(int x = 0; x < pixel_ges; x++){
        int diff = (int)gray[x]- (int)blur[x];
        sub[x] = (uint8_t)(diff & ~(diff >> 31)); // Zum schneller machen statt If-Abfrage
    }                                               // wenn blur größer wird diff negativ also 0
}                                                       // Oberstes Bit also 32 ist 1 bei 0
    