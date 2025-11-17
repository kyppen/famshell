#include <stdio.h>
#include <string.h>
#include <linux/limits.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/wait.h>
#include <sys/types.h>

#define MAX_ARGS 64
#define MAX_LINE 1024

int latest_status = 0;

// Read a line from stdin, returns 1 on success & -1 on fail
int readLine(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin) == NULL) {
        return -1;
    }
    return 1;
}

void reap_zombie_processes() {
    int status;
    pid_t pid;

    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        printf("Child process %d terminated with exit status %d\n", pid, WEXITSTATUS(status));
    }
}

// Parse input into args
int parseLine(char *line, char *args[]) {
    int argc = 0;
    char *token = strtok(line, " \t\r\n");
    //printf("%s\n", token);
    while (token != NULL && argc < MAX_ARGS - 1) {
        args[argc++] = token;
        token = strtok(NULL, " \t\r\n");
    }
    args[argc] = NULL;
    return argc;
}

int binary_executable(char **args, int backgroundProcess) {

    pid_t pid = fork(); // process id
    if (pid < 0) { // fork error
        perror("Error: Fork");
        return 1; // indicate error
    }

    if (pid == 0) {
        execvp(args[0], args); // execute the binary
        fprintf(stderr, "\n%s: command not found or not executable\n", args[0]);
        _exit(127); // "command not found" / exec error
    }

    if (backgroundProcess) {
        // We'll not wait and run the process in the background
        printf("background process started with pid %d\n", pid);
        return 0;
    }
    // parent process
    int status;
    if (waitpid(pid, &status, 0) < 0) {
        perror("Error: Waiting for Child Process");
        return 1;
    }
    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }
    if (WIFSIGNALED(status)) {
        return 128 + WTERMSIG(status);
    }
    return status;
}


int ls(char **args, int argc) {
    const char *path;

    if (argc < 2) {
        path = ".";
    }
    else {
        path = args[1];
    }

    DIR *dir;
    struct dirent *entry;
    dir = opendir(path);

    if (dir == NULL) {
        perror("Error: Opening Directory");
        return 1; // indicate error;
    }

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] != '.'){
            printf("%s\n", entry->d_name);
        }
    }
    closedir(dir);

    return 0;
}
int pwd() {
    char cwd[PATH_MAX];

    if (getcwd(cwd, sizeof(cwd)) == NULL) { // Get absolute path to current directory
        perror("pwd");
        return 1; // Non zero is Error
    }
    printf("%s\n", cwd);
    return 0;
}
int cd(char **args, int argc) {
    if (argc < 2) {
        fprintf(stderr, "cd: missing operand\n");
        return 1; // none zero indicate error
    }

    if (chdir(args[1]) != 0) {
        perror("cd");
        return 1;
    }
    return 0;
}


int main(void) {
    char line[MAX_LINE];
    char *args[MAX_ARGS];
    char cwd[PATH_MAX];

    while (1) {
        reap_zombie_processes();
        if (getcwd(cwd, sizeof(cwd)) == NULL) {
            perror("getcwd");
            printf("Famshell> ");
        }else {
            printf("%s : Famshell> ", cwd);
        }
        fflush(stdout);

        if (readLine(line, sizeof(line)) == -1) {
            printf("\n");
            break;
        }

        int argc = parseLine(line, args);
        if (argc == 0) {
            continue;
        }
        int backgroundProcess = 0;
        if (argc > 0 && strcmp(args[argc - 1], "&") == 0) {
            backgroundProcess = 1;
            args[argc - 1] = NULL;
            argc--;
        }
        if (strcmp(args[0], "exit") == 0) {
            break;
        }
        if (strcmp(args[0], "ls") == 0) {
            latest_status = ls(args, argc);
            continue;
        }
        if (strcmp(args[0], "pwd") == 0) {
            latest_status = pwd();
            continue;
        }
        if (strcmp(args[0], "cd") == 0) {
            latest_status = cd(args, argc);
            continue;
        }
        if (strcmp(args[0], "status") == 0) {
            printf("%d\n", latest_status);
            continue;
        }
        latest_status = binary_executable(args, backgroundProcess);
    }


    return 0;
}