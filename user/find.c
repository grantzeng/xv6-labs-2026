#include "kernel/types.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "kernel/stat.h"
#include "user/user.h"



void
find(char *path, char *target)
{   

}

int
main(int argc, char *argv[])
{

    switch (argc) {
        case 3: 
            find(argv[1], argv[2]); 
            break; 
        case 2: 
            find(".", argv[1]); 
            break;
        default: 
            fprintf(2, "usage: find [path] filename\n"); 
            exit(1);  
    }
    
    exit(0); 
}