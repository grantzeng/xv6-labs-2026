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
    */

    char c; 
    int n; 

    char buf[256]; 
    int len; 

    


  



} 