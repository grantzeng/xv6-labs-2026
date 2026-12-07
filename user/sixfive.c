#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"



int 
is_delimiter(char ch) { 
    return strchr(" -\r\t\n./,", ch) != 0; 
}

int 
is_digit(char ch) { 
    return ch >= '0' && ch <= '9'; 
}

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

        State machine with three states: 
        - between tokens (delimiters)
        - reading a digit (read until see delimiter, if see bad char, discard whole token)
        - bad token (discard until see delimiter)
    */

    char ch; 
    int n; 

    char tok[256]; 
    int len;

    int val; 

    // invariant: n > 0 -> ch holds the next byte to process
    while ((n = read(fd, &ch, sizeof ch)) > 0) {

        // discard delimiters
        while (n > 0 && is_delimiter(ch)) { 
            n = read(fd, &ch, sizeof ch); 
        }

        // Try to read current token digit
        len = 0; 
        while (n > 0 && is_digit(ch)) {
            tok[len] = ch;
            len++;  
            n = read(fd, &ch, sizeof ch); 
        }
         
        if (strchr(" -\r\t\n./,", ch) || n == 0) { 
            // end of valid token  
            if (len <= 0) { continue; } // empty token
            
            // assert len <= ((sizeof tok - 1) - 1)
            tok[len++] = '\0';
            val = atoi(tok); 
            if (val % 5 == 0 || val % 6  == 0) { 
                printf("%d\n", val); 
            } 

        } else { 
            // invalid token, skip to next delimiter
            while (n > 0 && ! is_delimiter(ch)) {
                n = read(fd, &ch, sizeof ch);
            }
        }

    }
    
    // n < 0, read error
    if (n < 0) { 
        fprintf(2, "sixfive: error reading file"); 
        close(fd); 
        exit(1); 
    } 
 
    // n = 0, EOF/normal exit
    close(fd); 
    exit(0); 
} 