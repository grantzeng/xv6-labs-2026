#include "kernel/types.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "kernel/stat.h"
#include "user/user.h"



int
find(char *path, char *filename)
{   
    char buf[512]; 
    char *p;
    char *q;  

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
        return -1; 
    }


    switch (st.type) { 
        case T_DEVICE: 
        case T_FILE:
            // Check if file or device is a match 
            q = path + strlen(path);
            while (q > path && *(q-1) != '/') { q--; } 

            if (strcmp(q, filename) == 0) {
                printf("%s\n", path); 
            }
         
            break; 

        case T_DIR: 

            // Check if current directory matches filename
            q = path + strlen(path);
            while (q > path && *(q-1) != '/') { q--; }

            if (strcmp(q, filename) == 0) {
                printf("%s\n", path); 
            }

            // Then try to recurse on directories
            if (strlen(path) + 1 + DIRSIZ + 1 > sizeof buf) { 
                printf("find: path too long\n"); 
                break; 
            }

            strcpy(buf, path); 
            p = buf + strlen(buf);
            *p++ = '/'; 
            
            while ((read(fd, &de, sizeof de)) == sizeof de) { 
                // append directory element to path in buffer
                memmove(p, de.name, DIRSIZ);
                q = p + DIRSIZ;
                *q = '\0'; 

                // skip current, parent and empty directories
                if (
                    strcmp(p, ".") == 0 ||strcmp(p, "..") == 0 ||
                    de.inum == 0 
                ) { 
                    continue; 
                }
            
                find(buf, filename); 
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