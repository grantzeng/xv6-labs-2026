#include "kernel/types.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "kernel/stat.h"
#include "user/user.h"



void
find(char *path, char *fname)
{

}

int
main(int argc, char *argv[])
{
    if (argc != 3) { 
        fprintf(2, "usage: find <path> <filename>\n"); 
        exit(1); 
    }


    
}