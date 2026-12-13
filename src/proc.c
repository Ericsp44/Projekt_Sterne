#include "proc.h"
#include "filter.h"

long get_available_cores(void)
{
    long n = sysconf(_SC_NPROCESSORS_ONLN) * 3 / 4;
    if (n < 1) n = 1;
    if (n > MQ_MAXMSG) n = MQ_MAXMSG;   // STOP-Nachrichten müssen in die Queue passen
    return n;
}

static void worker_main(mq *jobs, mq *done, mshm shm[])
{
    mq_message job;
    while (get_msg(jobs, &job) == 0)   // Fehler: Worker beendet sich, statt endlos zu loopen
    {
        if (job.type == JOB_STOP)
            break;

        switch (job.type)
        {
        case JOB_GRAYSCALE:
            grayscale(&shm[job.in], &shm[job.out], job.width, job.start_row, job.num_rows);
            break;
        case JOB_BLUR_HOR:
            blur_hor(&shm[job.in], &shm[job.out], job.width, job.start_row, job.num_rows, job.radius);
            break;
        case JOB_BLUR_VER:
            blur_ver(&shm[job.in], &shm[job.out], job.width, job.height, job.start_row, job.num_rows, job.radius);
            break;
        case JOB_SUB:
            sub(&shm[job.in], &shm[job.in2], &shm[job.out], job.width, job.start_row, job.num_rows);
            break;
        default:
            break;
        }
        if (send_msg(done, &job) < 0)
            break;
    }
}

long spawn_workers(long n, mq *jobs, mq *done, mshm shm[])
{
    long started = 0;
    fflush(NULL);   // sonst erben die Kinder den ungeflushten stdout-Puffer

    for (long i = 0; i < n; i++)
    {
        pid_t pid = fork();
        if (pid == -1)
        {
            perror("fork");
            continue;
        }
        if (pid == 0)
        {
            worker_main(jobs, done, shm);
            _exit(0);
        }
        started++;
    }
    return started;
}

void shutdown_workers(long started, mq *jobs)
{
    mq_message stop = { .type = JOB_STOP };
    for (long i = 0; i < started; i++)
        send_msg(jobs, &stop);   // genau eine STOP-Nachricht pro gestartetem Worker
    while (wait(NULL) > 0);
}

int run_phase(mq *jobs, mq *done, job_t tmpl, int height)
{
    int rows_per = (height + MQ_MAXMSG - 1) / MQ_MAXMSG;
    int sent = 0;

    for (int y = 0; y < height; y += rows_per)
    {
        job_t j = tmpl;
        j.start_row = y;
        j.num_rows  = (y + rows_per > height) ? height - y : rows_per;
        if (send_msg(jobs, &j) < 0)
            return -1;
        sent++;
    }

    mq_message reply;
    for (int i = 0; i < sent; i++)
        if (get_msg(done, &reply) < 0)
            return -1;
    return 0;
}