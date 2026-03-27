#include <stdio.h>
#include <string.h>
#include <stdlib.h> //malloc, free, exit
#include <unistd.h> //POSIX
#include <sys/wait.h> //wait
#include <linux/limits.h>

#define ARGS_COUNT 64
#define LINE_COUNT 1024
#define ARG_LEN 64
#define PIECE_OF_LINE 100

char* get_command(void);
char** parse(char* line);
int execute(char** args);
char** add_to_args(char** args, char* buf, int i, int* curr_len);

int main() {
    char *line;
    char **arguments;
    int status = 1;
    char curr_path[PATH_MAX];

    //Shell loop
    while(status) {
        if (getcwd(curr_path, sizeof(curr_path)) == NULL) {
            perror("Getting path filed");
            return 1;
        }
        printf("|%s> ", curr_path);
        
        line = get_command();
        if (line == NULL) {
            printf("Try again\n");
            continue;
        }
        arguments = parse(line);
        status = execute(arguments);

        free(line);

        if (arguments != NULL) {
            int j = 0;
            while (arguments[j] != NULL) {
                free(arguments[j]);
                j++;
            }
        }
        free(arguments);
    }

    return 0;
}

// We can use getline, but I want to try implement it on my own
char* get_command(void) {
    char *line = (char*) malloc(LINE_COUNT * sizeof(char));
    line[0] = '\0';
    int index;
    int line_lenght = LINE_COUNT;

    while(1) {
        index = strlen(line);

        if (index > 0 && line[index-1] == '\n') {
            return line;
        }

        if (PIECE_OF_LINE > line_lenght - index) {
            line_lenght += LINE_COUNT;
            char* temp = realloc(line, line_lenght);
            if (temp == NULL) {
                free(line);
                return NULL;
            }
            line = temp;
        }

        if (fgets(line + index, PIECE_OF_LINE, stdin) == NULL) {
            return line;
        }
    }
}

//Separated by spaces. Preparing for execvp
char** parse(char* line) {
    char** args;
    args = (char**) malloc(ARGS_COUNT * sizeof(char*));
    int args_len = ARGS_COUNT;
    int index = 0;

    char buf[64];
    buf[0] = '\0';
    int letter = 0;
    int len = strlen(line);

    // <= because strlen return lenght without \0
    for (int i=0;i<=len;i++) {
        if ((line[i] == ' ' || line[i] == '\n' || line[i] == '\0') && buf[0] != '\0') {
            buf[letter] = '\0';
            line[i] = '\0';
            args = add_to_args(args, buf, index, &args_len);
            index++;
            buf[0] = '\0';
            letter = 0;
        } else {
            buf[letter++] = line[i];
        }

        if (args == NULL) return NULL;
    }

    return add_to_args(args, NULL, index, &args_len);
}

char** add_to_args(char** args, char* buf, int i, int* curr_len) {
    if (i >= *curr_len) {
        *curr_len = *curr_len + ARGS_COUNT;
        char** temp = realloc(args, *curr_len * sizeof(char*));
        if (temp == NULL) {
            free(args);
            return NULL;
        }
        args = temp;
    }

    if (buf != NULL) {
        args[i] = strdup(buf); //I could do it with strcpy but I would need to mallock every ceil of table. strdup does it by itself
    } else {
        args[i] = NULL;
    }
    return args;
}

int get_len(char** arr) {
    int i = 0;

    while (arr[i] != NULL) {
        i++;
    }

    return i;
}

int execute(char** args) {
    if (strcmp(args[0], "cd") == 0 && get_len(args) != 2) {
        perror("Unknown command");
    } else if (strcmp(args[0], "cd") == 0 && get_len(args) == 2) {
        chdir(args[1]);
    } else if (strcmp(args[0], "exit") == 0) {
        return 0;
    }else {
        pid_t pid;
        int status;

        pid = fork();
        if (pid == 0) {
            if (execvp(args[0], args) == -1) perror("Unknown command");
            exit(EXIT_FAILURE);
        } else if (pid < 0) {
            perror("Error");
        } else {
            do {
                waitpid(pid, &status, WUNTRACED);
            } while (!WIFEXITED(status) && !WIFSIGNALED(status));
        }
    }

    return 1;
}
