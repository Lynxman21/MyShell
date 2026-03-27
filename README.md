# MyShell

Simple Unix shell written in C. Based on tutorial from link below and my university knowledge. 

## Available commands
+ `cd`
+ `exit`
+ Unix commands which are possible to execute with exec function (e.g. `ls`, `grep`, `cat`)

## How to run
Compile the code using GCC

```bash
gcc -o shell shell.c
./shell
```

## Comments
+ Do not use quotation markst. (e.g. instead of `grep "word" file` type `grep word file`)

## Links

[Poradnik](https://brennan.io/2015/01/16/write-a-shell-in-c/)