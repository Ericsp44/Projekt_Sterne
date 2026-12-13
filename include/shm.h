#ifndef SHM_H
#define SHM_H

#include <stdio.h>      
#include <stdlib.h>     
#include <fcntl.h>       
#include <unistd.h>
#include <sys/mman.h>


 typedef struct {
    const char* filename;
    size_t size;
    int fd;
    char* data;
} mshm;

void t_shm_create(mshm* shm_struct);
void t_shm_open(mshm* shm_struct);
void t_shm_close(mshm* shm_struct);


#endif