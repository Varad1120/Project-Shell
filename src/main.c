#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define LSH_RL_BUFFSIZE 1024
#define LSH_TOKEN_BUFSIZE 64
#define LSH_TOKEN_DELIM " \t\r\n\a"

int lsh_cd(char ** args);
int lsh_exit(char ** args);
int lsh_help(char ** args);

char * builtin_str[] = {
    "cd",
    "help",
    "exit"
};

int (* builtin_func[])(char **) = {
    &lsh_cd,
    &lsh_help,
    &lsh_exit
};

int lsh_num_builtins() {
    return sizeof(builtin_str) / sizeof(char *);
}

int lsh_cd(char ** args) {
    if(args[1] == NULL) {
        fprintf(stderr, "lsh: expected arguement to \"cd\"\n");
    } else {
        if(chdir(args[1]) != 0) {
            perror("lsh");
        }
    }

    return 1;
}

int lsh_help(char ** args) {
    int i;
    printf("Welcome to the lsh shell, created by Varad\n==========================================\nThe builtins are:\n");

    for(i = 0; i < lsh_num_builtins(); i++) {
        printf("  %s\n", builtin_str[i]);
    }

    printf("Use the man command for information on other programs.\n");
    return 1;
}

int lsh_exit(char ** args) {
    return 0;
}

int lsh_launch(char ** args) {
    pid_t pid, wpid;
    int status;

    pid = fork();
    if(pid == 0) {
        if(execvp(args[0], args) == -1) {
            perror("lsh");
        }
        exit(EXIT_FAILURE);
    } else if(pid < 0) {
        perror("lsh");
    } else {
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while(!WIFEXITED(status) && !WIFSIGNALED(status));
    }

    return 1;
}

char ** lsh_split_line(char * line) {
    int bufsize = LSH_TOKEN_BUFSIZE, position = 0;
    char ** tokens = malloc(bufsize * sizeof(char *));
    char * token;

    if(!tokens) {
        fprintf(stderr, "lsh: allocation error!\n");
        exit(EXIT_FAILURE);
    }

    token = strtok(line, LSH_TOKEN_DELIM);
    while(token != NULL) {
        tokens[position] = token;
        position++;

        if(position >= bufsize) {
            bufsize += LSH_TOKEN_BUFSIZE;
            tokens = realloc(tokens, bufsize * sizeof(char *));
            if(!tokens) {
                fprintf(stderr, "lsh: allocation error!\n");
                exit(EXIT_FAILURE);
            }
        }

        token = strtok(NULL, LSH_TOKEN_DELIM);
    }
    tokens[position] = NULL;
    return tokens;
}

char * lsh_read_line(void) {
    int bufsize = LSH_RL_BUFFSIZE;
    int position = 0;
    int c;
    char *buffer = malloc(sizeof(char) * bufsize);

    if(!buffer) {
        fprintf(stderr, "lsh: allocation error!\n");
        exit(EXIT_FAILURE);
    }

    while(1) {
        c = getchar();

        if(c == EOF || c == '\n') {
            buffer[position] = '\0';
            return buffer;
        } else {
            buffer[position] = c;
        }
        position++;

        if(position >= bufsize) {
            bufsize += LSH_RL_BUFFSIZE;
            buffer = realloc(buffer, bufsize);
            if(!buffer) {
                fprintf(stderr, "lsh: allocation error!\n");
                exit(EXIT_FAILURE);
            }
        }
    }
}

int lsh_execute(char ** args) {
    int i;

    if(args[0] == NULL) {
        return 1;
    }

    for(i = 0; i < lsh_num_builtins(); i++) {
        if(strcmp(args[0], builtin_str[i]) == 0) {
            return (* builtin_func[i])(args);
        }
    }

    return lsh_launch(args);
}

void lsh_loop(void) {
    char *line;
    char **args;
    int status;

    do {
        printf("> ");
        line = lsh_read_line();
        args = lsh_split_line(line);
        status = lsh_execute(args);

        free(line);
        free(args);
    } while (status);
}

void lsh_run_config(void) {
    char *home = getenv("HOME");
    if (home == NULL) {
        fprintf(stderr, "lsh: warning: HOME not set, skipping .lshrc\n");
        return;
    }

    char filepath[1024];
    snprintf(filepath, sizeof(filepath), "%s/.lshrc", home);

    FILE *fp = fopen(filepath, "r");
    if (fp == NULL) {
        return;
    }

    char *line = NULL;
    size_t len = 0;
    ssize_t nread;

    while ((nread = getline(&line, &len, fp)) != -1) {
        if (nread > 0 && line[nread - 1] == '\n') {
            line[nread - 1] = '\0';
        }

        char *trimmed = line;
        while (*trimmed == ' ' || *trimmed == '\t') trimmed++;
        if (*trimmed == '\0' || *trimmed == '#') continue;

        char **args = lsh_split_line(trimmed);
        lsh_execute(args);
        free(args);
    }

    free(line);
    fclose(fp);
}

int main(int argc, char **argv) {
    lsh_run_config();
    lsh_loop();

    return EXIT_SUCCESS;
}