#include<stdio.h>
#include <string.h>
#include "shm.h"

const char *filename = "data/heic1509a.bmp";
const char *shm_grayscale = "build/shm_grayscale";

int main()
{
   mshm test;
   test.filename = shm_grayscale;
   test.size = get_file_size(filename);
   
   create_shm(&test);
   open_shm(&test);
   strcpy(test.data, "Hallo Shared Memory");
   close_shm(&test);
   
}