#include "kernel/types.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "kernel/stat.h"
#include "user/user.h"



int
find(char *path, char *filename)
{   
    char buf[512]; 
    int fd; 
    struct dirent de; 
    struct stat st; 


    if ((fd = open(path, O_RDONLY)) < 0) { 
        fprintf(2, "find: cannot open %s\n", path); 
        return -1;  
    }

    if (fstat(fd, &st) < 0) {
        fprintf(2, "find: cannot stat %s\n", path);  
        close(fd); 
        return; 
    }

    switch (st.type) { 
        case T_DEVICE: 
        case T_FILE: 
            // Check match to file name 
            break; 

        case T_DIR: 
            // Recurse on directories
            break;
    }


    close(fd); 
    return; 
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