#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(int argc, char* argv[])
{

    if (argc != 2) { 
        fprintf(2, "usage: sixfive <file_path>\n"); 
        exit(1); 
    }

    int fd = open(argv[1], O_RDONLY); 
    if (fd < 0) { 
        fprintf(2, "could not open file"); 
        exit(1); 
    }  
    
    /*
        Naive solution: 
        - Does not handle if number is > 512 bytes
        - Does not handle if number is split between reads
    */
    char buf[512]; 
    int n;

    while ((n = read(fd, buf, sizeof(buf))) > 0) { 

        int s = 0; 
        for (int i = 0; i < n; i++) { 
            
            if (! strchr("-\r\t\n./", buf[i])) { 
                continue; 
            }
            
            if (strchr("-\r\t\n./", buf[s])) { 
                s = i + 1; 
                continue; 
            }

            // Numeric string to inspect
            int val = atoi(&buf[s]); 
            if (val % 5 == 0 || val % 6 == 0) {
                printf("%d\n", val); 
            }

            // Reset start of next string 
            s = i + 1; 
        }

    }

    close(fd);

    exit(0); 
}