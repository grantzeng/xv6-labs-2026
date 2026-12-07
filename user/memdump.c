#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

void memdump(char *fmt, char *data, int len);

int
main(int argc, char *argv[])
{
  if (argc == 1) {
    printf("Example 1:\n");
    int a[2] = {61810, 2026};
    memdump("ii", (char *)a, sizeof(a));

    printf("Example 2:\n");
    memdump("S", "a string", sizeof("a string"));

    printf("Example 3:\n");
    char *s = "another";
    memdump("s", (char *)&s, sizeof(s));

    struct sss {
      char *ptr;
      int num1;
      short num2;
      char byte;
      char bytes[8];
    } example;

    example.ptr = "hello";
    example.num1 = 1819438967;
    example.num2 = 100;
    example.byte = 'z';
    strcpy(example.bytes, "xyzzy");

    printf("Example 4:\n");
    memdump("pihcS", (char *)&example, sizeof(example));

    printf("Example 5:\n");
    memdump("sccccc", (char *)&example, sizeof(example));
  } else if (argc == 2) {
    // format in argv[1], up to 512 bytes of data from standard input.
    char data[512];
    int n = 0;
    memset(data, '\0', sizeof(data));
    while (n < sizeof(data)) {
      int nn = read(0, data + n, sizeof(data) - n);
      if (nn <= 0)
        break;
      n += nn;
    }
    memdump(argv[1], data, n);
  } else {
    printf("Usage: memdump [format]\n");
    exit(1);
  }
  exit(0);
}

void
memdump(char *fmt, char *data, int len)
{

  int remaining = len; 
  int i = 0; 
  char *ptr = data; 
  
  
  while (fmt[i] != '\0') {
    switch (fmt[i]) { 
      case 'i': 
        { 
          int val;  
          if (remaining - sizeof(int) < 0) { 
            fprintf(2, "memdump not enough data for 'X'\n"); 
            exit(1); 
          }
        
          memcpy(&val, ptr, sizeof(int));
          printf("%d\n", val); 
        
          remaining -= sizeof(int); 
          ptr += sizeof(int); 
        }
        break; 
      case 'p': 
        {
          long val; 
          if (remaining - sizeof(long) < 0) { 
            fprintf(2, "memdump: not enough data for 'X'\n"); 
            exit(1); 
          }

          memcpy(&val, ptr, sizeof(long)); 
          printf("%lx\n", val); 

          remaining -= sizeof(long); 
          ptr += sizeof(long); 
        }      
        break; 
      case 'h':
        {
          short val; 
          if (remaining - sizeof(short) < 0) { 
            fprintf(2, "memdump: not enough data for 'X'\n"); 
            exit(1); 
          }

          memcpy(&val, ptr, sizeof(short)); 
          printf("%d\n", val); 

          remaining -= sizeof(short); 
          ptr += sizeof(short); 
        }
        break; 
      case 'c':
        {
          char val; 
          if (remaining - sizeof(char) < 0) { 
            fprintf(2, "memdump: not enough data for 'X'\n"); 
            exit(1); 
          }
          memcpy(&val, ptr, sizeof(char));
          
          printf("%c\n", val); 

          remaining -= sizeof(char); 
          ptr += sizeof(char); 
        }

        break;
        
      case 's':
        {
          // Next 64 bits contain an address to a string
          uint64 raw_addr; 
          if (remaining - sizeof(uint64) < 0) { 
            fprintf(2, "memdump: not enough data for 'X'\n");
            exit(1); 
          } 

          memcpy(&raw_addr, ptr, sizeof(raw_addr)); 
          
          printf("%s\n", (char *) raw_addr);
          
          remaining -= sizeof(uint64); 
          ptr += sizeof(uint64); 
        }
        break;
      case 'S':
        // Print the rest of the string and exit
        printf("%s\n", ptr); 
        break; 
      default: 
        break; 
    } 

    i++; 
  }



}
