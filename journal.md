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