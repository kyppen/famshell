
# Famshell

This project is a simple shell interactive shell implemented in C.
It supports basic commands like ls, pwd, cd, status and can execute external programs using fork & execvp pattern. The shell keeps track of he lastest exit status code through a global variable.

## Requirements
* gcc/clang
* Linux

## Features:
The shell implements the following functionality:
Interactive prompt, that includes the current working directory
```text
/home/user/shell : famshell>
```
- Reads a line from the user
- Parses input into commands and arguments
- Executes commands then repeats
- Allows for process to be run in the background using `&`
- Eliminates background processes after they finish through a clean up step

**built-in commands**

* pwd - prints the current working directory
* cd <DIRECTORY> - changes the current working directory
* ls - lists the contents of the current directory
* status - prints the exit status of the last command
* exit - terminates the shell

**External commands**
- If the input is not recognized as a built-in command, the shell executes it as an external program
- It uses fork() to create a child process and exec() to execute the external program
- The parent process waits for the child to finish with `waitpid()` and records the exit status.

When a command is not a built-in and does not contain /, the shell uses execvp(), which automatically searches through the directories listed in the PATH environment variable to find the correct binary.

If a process is started with the `&` the process will be ran in the background. To deal with zombie process we have a clean up step in the `reap_zombie_processes()`. It catches finished processes and terminates the process.

**build command & execute**  

```text
gcc -std=c99 -Wall -Wextra -o famshell famshell.c  
``` 
```text
./famshell
``` 
**Example session**
```text
/home/users/ide/famshell : Famshell> ls
CMakeLists.txt
cmake-build-debug
famshell.c
README.MD
famshell
/home/users/ide/famshell : Famshell> pwd
/home/users/ide/famshell
/home/users/ide/famshell : Famshell> cd ..
/home/users/ide : Famshell> cd famshell
/home/users/ide/famshell : Famshell> sleep 5 &
background process started with pid 6453
/home/users/ide/famshell : Famshell> /bin/echo hello github
hello github
Child process 6453 terminated with exit status 0
/home/users/ide/famshell : Famshell> status
0
/home/users/ide/famshell : Famshell> exit
```



