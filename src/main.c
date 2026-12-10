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
#include "job.h"

const char *filename = "data/heic1509a.bmp";

const char *shm_bmp       = "build/shm_bmp";
const char *shm_grayscale = "build/shm_grayscale";
const char *shm_tmp       = "build/shm_tmp";
const char *shm_blur      = "build/shm_blur";
const char *shm_sub       = "build/shm_sub";

const char *out_bmp = "build/sub.bmp";

const char *mq_jobs_name = "/mq_jobs";
const char *mq_done_name = "/mq_done";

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
            if (v > 255) v = 255;
            dst[3 * x] = dst[3 * x + 1] = dst[3 * x + 2] = (uint8_t)v;
        }
    }
}

static double now_sec(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

int main()
{
    double t0 = now_sec();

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

    mshm shm[SHM_COUNT];
    shm[SHM_BMP].filename  = shm_bmp;
    shm[SHM_GRAY].filename = shm_grayscale;
    shm[SHM_TMP].filename  = shm_tmp;
    shm[SHM_BLUR].filename = shm_blur;
    shm[SHM_SUB].filename  = shm_sub;

    writeImageHeader(&image);
    printHeaderInfo(&image);


    size_t size = image.header->bfSize - image.header->bfOffBits;
    for (int i = 0; i < SHM_COUNT; i++)
    {
        shm[i].size = size;
        t_shm_create(&shm[i]);
        t_shm_open(&shm[i]);
    }

    int width  = image.info_header->biWidth;
    int height = abs(image.info_header->biHeight);
    int radius = 2;

    writeFileToSHM(&shm[SHM_BMP], &image);

    mq jobs = { .name = mq_jobs_name };
    mq done = { .name = mq_done_name };
    if (open_mq(&jobs) < 0 || open_mq(&done) < 0)
        return 1;

    long n = spawn_workers(get_available_cores(), &jobs, &done, shm);   // erst NACH t_shm_open und open_mq
    if (n == 0)
    {
        fprintf(stderr, "Kein Worker gestartet\n");
        return 1;
    }

    job_t base = { .width = width, .height = height, .radius = radius };
    job_t j;
    int ok = 1;

    j = base; j.type = JOB_GRAYSCALE; j.in = SHM_BMP;  j.out = SHM_GRAY;
    ok = ok && run_phase(&jobs, &done, j, height) == 0;
    printf("Grayscale: %s\n", ok ? "fertig" : "FEHLER"); fflush(stdout);

    j = base; j.type = JOB_BLUR_HOR;  j.in = SHM_GRAY; j.out = SHM_TMP;
    ok = ok && run_phase(&jobs, &done, j, height) == 0;
    printf("Blur horizontal: %s\n", ok ? "fertig" : "FEHLER"); fflush(stdout);

    j = base; j.type = JOB_BLUR_VER;  j.in = SHM_TMP;  j.out = SHM_BLUR;
    ok = ok && run_phase(&jobs, &done, j, height) == 0;
    printf("Blur vertikal: %s\n", ok ? "fertig" : "FEHLER"); fflush(stdout);

    j = base; j.type = JOB_SUB;       j.in = SHM_GRAY; j.in2 = SHM_BLUR; j.out = SHM_SUB;
    ok = ok && run_phase(&jobs, &done, j, height) == 0;
    printf("Sub: %s\n", ok ? "fertig" : "FEHLER"); fflush(stdout);

    shutdown_workers(n, &jobs);
    printf("Worker beendet\n"); fflush(stdout);

    if (ok)
    {
        gray_to_bmp_layout(&shm[SHM_SUB], &shm[SHM_BMP], width, height, 10);
        writeSHMToFile(&image, &shm[SHM_BMP], out_bmp);
    }

    close_mq(&jobs); close_mq(&done);
    unlink_mq(&jobs); unlink_mq(&done);
    fclose(fptr);

    printf("Laufzeit: %.6f Sekunden\n", now_sec() - t0);
    return ok ? 0 : 1;
}