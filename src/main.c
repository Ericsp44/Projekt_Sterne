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

const char* shm_bmp = "build/shm_bmp";

const char* shm_grayscale = "build/shm_grayscale";
const char* grayscale_bmp = "build/grayscale.bmp";

const char* mq_name = "/mq";


int main()
{
   FILE* fptr = fopen(filename, "rb");
   if (fptr == NULL) {
        perror("Error opening file");
        return 1;
    }
   
   t_bmp_header header;
   t_bmp_infoheader info_head;
   t_image image;
   image.header = &header;
   image.info_header = &info_head;
   image.fptr = fptr;

   mshm bmp;
   bmp.filename = shm_bmp;

   mshm grayscale;
   grayscale.filename = shm_grayscale;
   
   writeImageHeader(&image); 
   grayscale.size = image.header->bfSize - image.header->bfOffBits; // Immer nach write ImageHeader weil sonst leer   
   bmp.size = grayscale.size;
   printHeaderInfo(&image);

   t_shm_create(&grayscale);
   t_shm_open(&grayscale);
   t_shm_create(&bmp);
   t_shm_open(&bmp);

   writeFileToSHM(&grayscale, &image);

   printf("%d / %d = %d\n", (image.header->bfSize - image.header->bfOffBits), 24, ((image.header->bfSize - image.header->bfOffBits) / 24));


   grayscale(bmp, &grayscale);
   //grayscale();


   writeSHMToFile(&image, &grayscale, grayscale_bmp);
   
   fclose(fptr);
   return 0;
   
}
