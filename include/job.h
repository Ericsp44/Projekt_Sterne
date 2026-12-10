#ifndef JOB_H
#define JOB_H

typedef enum {
    JOB_STOP      = 0,
    JOB_SUB       = 1,
    JOB_BLUR_VER  = 2,
    JOB_BLUR_HOR  = 3,
    JOB_GRAYSCALE = 4
} job_type;

typedef enum { SHM_BMP, SHM_GRAY, SHM_TMP, SHM_BLUR, SHM_SUB, SHM_COUNT } shm_id;

typedef struct {
    job_type type;
    int width, height;
    int start_row, num_rows;
    int radius;
    shm_id in, in2, out;
} job_t;

#endif