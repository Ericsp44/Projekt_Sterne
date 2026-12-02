#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <fcntl.h>

#include "shm.h"
#include "proc.h"
#include "mq.h"

const char* filename = "data/heic1509a.bmp";
const char* shm_grayscale = "build/shm_grayscale";

const char* mq_name = "/mq";


int main()
{

   mq my_queue;
   my_queue.name = mq_name;
   mq_message msg;

   if(!fork()) // Child
   {

      snprintf(msg.msg, sizeof(msg.msg), "PID %d", (int)getpid());
      msg.msg_len  = strlen(msg.msg) + 1;   // inkl. \0
      msg.msg_prio = 10;

      send_msg(&my_queue, &msg);
      _exit(0);
   } else // Parent
   {
      while (wait(NULL) > 0);
      get_msg(&my_queue, &msg);
      printf("MSG: %s\nMY PID: %d\n", msg.msg, getpid());
   }


   return 0;
   
}
