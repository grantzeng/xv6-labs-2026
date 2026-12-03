#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"



int
main(int argc, char* argv)
{

    if (argc != 2) { 
        fprintf(2, "usage: sixfive <file_path>\n"); 
        exit(1); 
    }

    int fd = open(&argv[1], O_RDONLY); 
    if (fd < 0) { 
        fprintf(2, "could not open file"); 
        exit(1); 
    }



    close(fd);

}