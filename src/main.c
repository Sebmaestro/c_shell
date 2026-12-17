#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <limits.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_ARGS 64

/**
 *
 * returns: bytes read
 */
ssize_t readInputFromUser(char **buffer, size_t *size)
{
    // printf("%p\n", **buffer);
    ssize_t bytesRead = 0;
    bytesRead = getline(buffer, size, stdin);

    // ctrl-D
    if (bytesRead == -1)
        return -1;

    // Get index of \n in order to remove it
    int index = strcspn(*buffer, "\n");
    (*buffer)[index] = '\0';

    return bytesRead;
}

/**
 *
 * returns: nr of words
 */
int parseCommand(char *buffer, char *args[])
{
    char *subString = NULL;
    subString = strtok(buffer, " \t");
    args[0] = subString;
    if (args[0] == NULL)
    {
        return 0; // If empty command
    }
    int i = 1;
    while (subString != NULL && i < MAX_ARGS)
    {
        subString = strtok(NULL, " \t");
        args[i] = subString;
        i++;
    }

    return i - 1;
}

/**
 * DEBUG: skriver ut alla ord i args (ta bort anropet när du inte behöver det)
 */
void debugPrintArgs(char *args[])
{
    int d = 0;
    for (; args[d] != NULL; d++)
    {
        printf("[DEBUG] args[%d] = \"%s\"\n", d, args[d]);
    }
    printf("[DEBUG] antal ord: %d\n", d);
}

/**
 *
 *
 */
void applyRedirect(char *file, int nr)
{

    int fd = 0;

    // Redirecting STDOUT
    if (nr == 1)
    {
        if ((fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644)) == -1)
        {
            perror("open");
            exit(1);
        }

        if (dup2(fd, STDOUT_FILENO) == -1)
        {
            perror("dup2");
            exit(1);
        }
        close(fd);
    }
    // Redirecting STDIN
    else 
    {
        if((fd = open(file, O_RDONLY)) == -1)
        {
            perror("open");
            exit(1);
        }

        if (dup2(fd, STDIN_FILENO) == -1)
        {
            perror("dup2");
            exit(1);
        }
        close(fd);
    }
}

/**
 * Fork the program
 */
void runCommand(char *args[], char *outFile, char *inFile)
{
    int pid = fork();

    if (pid == -1)
    {
        perror("error when forking");
        exit(1);
    }
    // child
    if (pid == 0)
    {
        // if > was found
        if (outFile != NULL)
        {
            applyRedirect(outFile, 1);
        }
        // if < was found
        if(inFile != NULL) 
        {
            applyRedirect(inFile, 2);
        }

        // printf("In child executing -> %s\n", args[0]);
        execvp(args[0], args);

        perror(args[0]);
        exit(1);
    }
    // parent
    else if (pid > 0)
    {
        waitpid(pid, NULL, 0);
    }
}

/**
 * Prints the shell prompt, including cwd
 */
void printPrompt()
{

    char *buffer = malloc(sizeof(char) * PATH_MAX);

    if (getcwd(buffer, PATH_MAX) == NULL)
    {
        perror("getcwd");
        printf("myshell$ ");
    }
    else
    {
        printf("myshell: %s$ ", buffer);
    }
    free(buffer);
}

/**
 * Runs builtin commands like cd and exit
 */
int runBuiltins(char *args[])
{
    if (strcmp(args[0], "cd") == 0)
    {
        if (args[1] == NULL)
        {
            if (chdir(getenv("HOME")) == -1)
            {
                perror("Changing to home directory");
            }
        }
        else if (chdir(args[1]) == -1)
        {
            perror("change dir");
        }

        return 0;
    }
    if (strcmp(args[0], "exit") == 0)
    {
        return 2;
    }
    return 1;
}

/**
 * Checks for redirect and if found, returns the filename coming after
 *
 * returns: filename
 */
void checkForRedirect(char *args[], char **inFile, char **outFile)
{
    int i = 0;
    while (args[i] != NULL)
    {
        if (strcmp(args[i], ">") == 0)
        {
            if (args[i + 1] == NULL)
            {
                fprintf(stderr, "Missing filename\n");
            }
            else
            {
                *outFile = args[i + 1];
                args[i] = NULL;
                // printf("outfile = %s\n", *outFile);
            }
        }
        else if (strcmp(args[i], "<") == 0)
        {
            if (args[i + 1] == NULL)
            {
                fprintf(stderr, "Missing filename\n");
            }
            else
            {
                *inFile = args[i + 1];
                args[i] = NULL;
            }
        }
        i++;
    }
}

int main(void)
{
    char *buffer = NULL;
    size_t size = 0;

    // main shell loop
    while (1)
    {
        char *args[64] = {0};
        printPrompt();

        // ctrl-D breaks loop
        if (readInputFromUser(&buffer, &size) == -1)
        {
            break;
        }

        // Cut command up into words/args
        int nrOfCommands = parseCommand(buffer, args);

        char *outFile = NULL;
        char *inFile = NULL;

        checkForRedirect(args, &inFile, &outFile);

        if (nrOfCommands == 0) // If no commands, continue loop from start
        {
            continue;
        }
        int code = runBuiltins(args);
        if (code == 0)
        {
            continue;
        }
        else if (code == 2)
        {
            break;
        }

        runCommand(args, outFile, inFile);

        // debugPrintArgs(args);
    }
    free(buffer);
    printf("Exiting...\n");
}