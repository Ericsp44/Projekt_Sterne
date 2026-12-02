#ifndef PROC_H
#define PROC_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

long get_available_cores(void);
void generic_process(void);
void create_processes(void);

#endif