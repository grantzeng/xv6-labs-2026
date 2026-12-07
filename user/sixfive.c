#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(int argc, char* argv[])
{

    int fd; 
    switch (argc) {
        case 1: 
            fd = 0; 
            break; 
        case 2: 
            fd = open(argv[1], O_RDONLY); 
            if (fd < 0) { 
                fprintf(2, "sixfive: could not read file"); 
                exit(1); 
            }
            break; 
        default: 
            fprintf(2, "usage: sixfive (<file_path>)?"); 
            exit(0); 
    }

    /*
        Lex the tokens
        - How do I do this without explicitly encoding a state flag

    
    */

    char c; 
    int n; 

    char buf[256]; 
    int len = 0; 

    int flag = 0; // 
    // n > 0: lex input stream
    while ((n = read(fd, &c, sizeof(c)))) {

        switch (flag) { 
            case 0: // looking for a digit 

                if (strchr(c, " -\r\t\n./,")) { 
                    // Saw digit token terminator
                    
                    buf[len++] = '\0'; 
                    
                    int val = atoi(&buf); 
                    if (val % 5 == 0 || val % 6 == 0) { 
                        printf("%d\n", val); 
                    }
                    
                    len = 0;
                    flag = 1; // switch to looking for token  
                } else if (strchr(c, "0123456789")) { 
                    buf[len++] = c; 
                
                    
                } else {
                    // switch to looking for delimiter
                    
                    flag = 1; 
                }


                break; 
            case 1:   // look for token 
                if 

                break; 
        }
    }
    

    // n <= 0, read error
    if (n < 0) { 
        fprintf(2, "sixfive: error reading file"); 
        close(fd); 
        exit(1); 
    } 
 
    // n = 0, EOF, normal exit
    close(fd); 
    exit(0); 
} 