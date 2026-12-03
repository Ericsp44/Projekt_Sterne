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

   bmp_header head;
   bmp_infoheader info_head;
   additional_info add_info;

   mshm grayscale;
   grayscale.filename = shm_grayscale;
   create_shm(&grayscale);

   file_to_struct(filename, &head, &info_head, &add_info);

   printStructInfo(&head, &info_head);
   printf("%d\n", add_info.colorSize);


   //open_shm(&grayscale);

   mq_unlink(mq_name);
   return 0;
   
}
