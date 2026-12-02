#include "shm.h"

long get_file_size(const char* filename)
{
    long fs;

    FILE* fptr;
    fptr = fopen(filename, "r");
    if (fptr == NULL) {
        perror("File could not open for file size");
        return 1;
    }
    else{
        fseek(fptr, 0L, SEEK_END);
        fs = ftell(fptr);
        fclose(fptr);
        return fs;
    }
}

void create_shm(mshm* shm_struct)
{
    shm_struct->fd = open(shm_struct->filename, O_CREAT | O_RDWR, 0600);

    if (shm_struct->fd == -1) {
        perror("SHM creation");
        printf("Error creating %s\n", shm_struct->filename);
        exit(1);
    }
    
    if (ftruncate(shm_struct->fd, shm_struct->size) == -1) {
        perror("ftruncate");
    }
}

void open_shm(mshm* shm_struct)
{
    char* data;
    data = mmap((void*)0, shm_struct->size, PROT_READ | PROT_WRITE, MAP_SHARED, shm_struct->fd, 0);
    if (data == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }
    
    shm_struct->data = data;
    
}

void close_shm(mshm* shm_struct)
{
    munmap(shm_struct->data, shm_struct->size);
}