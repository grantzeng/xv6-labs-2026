#include "kernel/types.h"
#include "user/user.h"

void 
sleep(int n) 
{
    pause(n); 
    printf("slept for %d ticks\n", n); 
}

int 
main(int argc, char *argv[])
{   
    int n; 

    if (argc != 2) {
        fprintf(2, "usage: sleep n\n"); 
        exit(1); 
    }
    
    n = atoi(argv[1]); 

    sleep(n); 
    exit(0); 
}