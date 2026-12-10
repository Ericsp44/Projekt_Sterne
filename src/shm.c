#include "shm.h"


void t_shm_create(mshm* shm_struct)
{
    shm_struct->fd = open(shm_struct->filename, O_CREAT | O_RDWR, 0600);

    if (shm_struct->fd == -1) {
        perror("SHM creation");
        printf("Error creating %s\n", shm_struct->filename);
    }
    
    if (ftruncate(shm_struct->fd, shm_struct->size) == -1) {
        perror("ftruncate");
    }
}

void t_shm_open(mshm* shm_struct)
{
    char* data;
    data = mmap(NULL, shm_struct->size, PROT_READ | PROT_WRITE, MAP_SHARED, shm_struct->fd, 0);
    if (data == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }
    
    shm_struct->data = data;
    
}

void t_shm_close(mshm* shm_struct)
{
    munmap(shm_struct->data, shm_struct->size);
}