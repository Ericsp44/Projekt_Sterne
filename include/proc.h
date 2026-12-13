#ifndef PROC_H
#define PROC_H

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include "shm.h"
#include "mq.h"

long get_available_cores(void);
long spawn_workers(long n, mq *jobs, mq *done, mshm shm[]);   // liefert Anzahl gestarteter Worker
void shutdown_workers(long started, mq *jobs);
int  run_phase(mq *jobs, mq *done, job_t tmpl, int height);   // 0 = ok, -1 = Fehler

#endif