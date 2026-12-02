#ifndef SHM_H
#define SHM_H

#include <stdio.h>      
#include <stdlib.h>     
#include <fcntl.h>       
#include <unistd.h>
#include <sys/mman.h>

long get_file_size(const char* filename);

typedef struct {
    const char* filename;
    int size;
    int fd;
    char* data;
} mshm;

void create_shm(mshm* shm_struct);
void open_shm(mshm* shm_struct);
void close_shm(mshm* shm_struct);


#endif