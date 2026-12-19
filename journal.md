# 2026-11-25 Wed

### 3:08pm 
Trying to implement `sleep`


# 2026-11-30 Mon 
### 5:10pm 

What parts of the codebase do I need to change, to implement `sleep`



### How to implement `sleep`

Create file in userland at `user\sleep.c` 

In the Makefile, update  `UPROGS` to mention `sleep`

Read and validate `argv`, `argc`. 

_Useful things_: `user.h` has the interfaces available (kernel has separate internal interfaces which userland program shouldn't use), `grep -Rn` to look for lines in codebase. 


# 2026-12-03 Thu
### 5:29pm 
Working on `sixfive`

`user.h` contains basic functions/syscalls available to an application level program. 

`grep -Rn <string>` recursively search current folder to look for matches to `<string>`  


### `sixfive`
`make qemu` to compile

Ctrl + A then release and press X to exit `qemu` if you want to just kill the kernel

### 7:01pm 

Naive `sixfive` is mostly working but for some reason I can't read the last line of the file? 

### 7:09pm 
`sixfive` updated to use `strchr`


### 11:03pm 
`TODO`: Think about how you write this as a proper lexer, I don't really like my current solution. 

# 2026-12-07 Mon 
### 1:19pm 
I don't really like my current implementation of `sixfive` (basically it should be a small lexer) because the code looks too much like spaghetti for my tastes still. However, it works. 

> TODO: See if you can write this code more expressively.  

### 6:53pm 
`memdump` mostly an exercise in casting pointers etc. correctly

### 7:09pm 
Tomorrow, abstract out the repeated code. 


# 2026-12-10 Thu 
### 4:39pm 

Things to do this afternoon: 
- Refactor `memdump` (as a drill to check you know how to handle pointers) 
- Stub `find`

### 6:00pm 

Get up early tomorrow and read the docs to implement `find`, you need to recap various bits of syntax first. It's a bit slow because you haven't written C by hand for a while


# 2026-12-14 Mon
### 5:10pm 
Taking a _surprisingly_ long time to implement `find` from scratch, I think am just very rusty with C/Unix at the moment. I think it would be worth revisiting the tutorial problems from 1521. 


```c


// fstat retrieves information from teh inode  that a file descriptor refers to
struct stat { 
    int dev; 
    uint ino; 
    short type; // T_DIR | T_FILE | T_DEVICE 
    short nlinks; //  
    uint64 size; 
}


```


`fstat` is the same as `stat` only you pass in the `fd` instead of 


The other difficulty is that if I was writing in Python I'd've just solved this with `pathlib`, but here we're having to buffer and process the strings ourselves.



### 6:04pm 
I think for now, just implement traversal


### 6:07pm 
Come back after reading about `struct stat` and `struct dirent`. Basically you've forgotten all the file related stuff. 



# 2026-12-19
### 12:29pm 
I think for now: use the file system interface and see if you can at least do the traversal, before dealing with the string matching.



### 12:56pm 

The issue is possibly not understanding how to manipulate character buffers. I think `find` is an exercise in manipulating a buffer. 