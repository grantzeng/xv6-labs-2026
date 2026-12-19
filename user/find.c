#include "kernel/types.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "kernel/stat.h"
#include "user/user.h"



int
find(char *path, char *filename, int i)
{   
    printf("%d\n", i); 
    // char buf[512]; 
    int fd; 
    struct dirent de; 
    struct stat st; 
    int n; 


    if ((fd = open(path, O_RDONLY)) < 0) { 
        fprintf(2, "find: cannot open %s\n", path); 
        return -1;  
    }

    if (fstat(fd, &st) < 0) {
        fprintf(2, "find: cannot stat %s\n", path);  
        close(fd); 
        return -1; 
    }

    switch (st.type) { 
        case T_DEVICE: 
        case T_FILE:
            // printf("%s\n", de.name); 
            break; 

        case T_DIR: 
            /*
                xv6 has no readdir/openddir so you have to handle this yourself
            
            */
            while ((n = read(fd, &de, sizeof de)) == sizeof de) { 
                if (
                    strcmp(de.name, ".") == 0 || 
                    strcmp(de.name, "..") == 0
                ) {
                    // Avoid infinite recursion
                    continue; 
                }
                
                printf("%s\n", de.name); 
                find(de.name, filename, i + 1); 
            } 
            
            break;
    }


    close(fd); 
    return 0;
}

int
main(int argc, char *argv[])
{

    switch (argc) {
        case 3: 
            find(argv[1], argv[2], 0); 
            break; 
        case 2: 
            find(".", argv[1], 0); 
            break;
        default: 
            fprintf(2, "usage: find [path] filename\n"); 
            exit(1);  
    }

    exit(0); 
}