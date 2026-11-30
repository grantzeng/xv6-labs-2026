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
