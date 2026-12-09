#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <time.h>


#include "shm.h"
#include "proc.h"
#include "filter.h"
#include "file_copy.h"
#include "mq.h"

const char *filename = "data/heic1509a.bmp";

const char *shm_bmp = "build/shm_bmp";
const char *shm_grayscale = "build/shm_grayscale";
const char *shm_tmp = "build/shm_tmp";
const char *shm_blur = "build/shm_blur";
const char *shm_sub = "build/shm_sub";

const char *out_bmp = "build/sub.bmp";

const char *mq_name = "/mq";

// Graustufen (1 Byte/Pixel) -> 24-Bit-BMP-Layout (R=G=B, Zeilen auf 4 Byte gepaddet)
static void gray_to_bmp_layout(const mshm *gray, mshm *out, int width, int height, int gain)
{
    const uint8_t *g = (const uint8_t *)gray->data;
    uint8_t *o = (uint8_t *)out->data;
    int stride = (width * 3 + 3) & ~3;

    for (int y = 0; y < height; y++)
    {
        const uint8_t *src = g + (size_t)y * width;
        uint8_t *dst = o + (size_t)y * stride;
        for (int x = 0; x < width; x++)
        {
            int v = src[x] * gain;
            if (v > 255)
                v = 255;
            dst[3 * x] = dst[3 * x + 1] = dst[3 * x + 2] = (uint8_t)v;
        }
    }
}

int main()
{
    clock_t start, end;
    start = clock();

    FILE *fptr = fopen(filename, "rb");
    if (fptr == NULL)
    {
        perror("Error opening file");
        return 1;
    }

    t_bmp_header header;
    t_bmp_infoheader info_head;
    t_image image;
    image.header = &header;
    image.info_header = &info_head;
    image.fptr = fptr;

    mshm bmp;
    bmp.filename = shm_bmp;
    mshm gray;
    gray.filename = shm_grayscale;
    mshm tmp;
    tmp.filename = shm_tmp;
    mshm blur;
    blur.filename = shm_blur;
    mshm sub_img;
    sub_img.filename = shm_sub;

    writeImageHeader(&image);
    printHeaderInfo(&image);

    if (info_head.biBitCount != 24 || info_head.biCompression != 0)
    {
        fprintf(stderr, "Nur unkomprimierte 24-Bit-BMPs werden unterstuetzt\n");
        fclose(fptr);
        return 1;
    }

    size_t size = image.header->bfSize - image.header->bfOffBits;
    bmp.size = gray.size = tmp.size = blur.size = sub_img.size = size;

    t_shm_create(&bmp);     t_shm_open(&bmp);
    t_shm_create(&gray);    t_shm_open(&gray);
    t_shm_create(&tmp);     t_shm_open(&tmp);
    t_shm_create(&blur);    t_shm_open(&blur);
    t_shm_create(&sub_img); t_shm_open(&sub_img);

    int width = image.info_header->biWidth;
    int height = abs(image.info_header->biHeight);
    int radius = 5;

    writeFileToSHM(&bmp, &image);

    grayscale(&bmp, &gray, width, 0, height);
    blur_hor(&gray, &tmp, width, 0, height, radius);
    blur_ver(&tmp, &blur, width, height, 0, height, radius);
    sub(&gray, &blur, &sub_img);

    gray_to_bmp_layout(&sub_img, &bmp, width, height, 10);
    writeSHMToFile(&image, &bmp, out_bmp);

    fclose(fptr);


    end = clock();
    double runtime = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Laufzeit: %.6f Sekunden\n", runtime);

    return 0;
}