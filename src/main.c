#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <fcntl.h>

#include "shm.h"
#include "proc.h"
#include "filter.h"
#include "file_copy.h"
#include "mq.h"

const char* filename = "data/heic1509a.bmp";
const char* shm_grayscale = "build/shm_grayscale";

const char* mq_name = "/mq";


int main()
{
   FILE* fptr = fopen(filename, "rb");
   t_bmp_header header;
   t_bmp_infoheader info_head;
   t_image image;
   image.header = &header;
   image.info_header = &info_head;
   image.fptr = fptr;

   writeImageHeader(&image);
   printHeaderInfo(&image);
   
   return 0;
   
}
