#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <fcntl.h>

#include "shm.h"
#include "proc.h"

const char *filename = "data/heic1509a.bmp";
const char *shm_grayscale = "build/shm_grayscale";

int main()
{

   create_processes();

   return 0;
   
}