#include "proc.h"

long get_available_cores()
{
    long available_cores = sysconf(_SC_NPROCESSORS_ONLN);
    long cores_to_utilize = available_cores * 3/4;
    return cores_to_utilize;
}

void generic_process()
{
    printf("PID: %d PPID: %d\n", getpid(), getppid());
    fflush(stdout);
}

void create_processes()
{
    long available_cores = get_available_cores();
    printf("Available Cores: %ld\n", available_cores);
    pid_t pid;

    for(long i = 0; i < available_cores; i++)
    {
        pid = fork();

        if(pid == -1){
            perror("Process Create Error");
        }

        if(pid == 0){
            generic_process();
            _exit(0);
        }

    }
   
    while (wait(NULL) > 0);
}