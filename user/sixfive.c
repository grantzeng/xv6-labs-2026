#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
is_delimiter(char c) { 

    char delimiters[] = { '-', '\r', '\t', '\n', '.', '/', '\0' }; 

    for (int i = 0; i <= sizeof delimiters; i++) { 
        if (c == delimiters[i]) { 
            return 1; 
        } 
    }

    return 0;  
}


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
        printf("hello");

        int s = 0; 
        for (int i = 0; i < sizeof(buf); i++) { 
            
            if (! is_delimiter(buf[i])) { 
                continue; 
            }
            
            
            // Potential end of stirng 
            buf[i] = '\0'; 

            if (is_delimiter(buf[s])) { 
                s = i + 1; 
                continue; 
            }

            // Numeric string to inspect
            int val = atoi(&buf[s]); 
            printf("hi");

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