#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ARGS 64

/**
 *
 * returns: bytes read
 */
ssize_t readInputFromUser(char **buffer, size_t *size)
{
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
        return 0; // If empty command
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

int main(void)
{
    char *buffer = NULL;
    size_t size = 0;
    char *args[64] = {0};

    // main shell loop
    while (1)
    {
        printf("myshell$ ");

        if (readInputFromUser(&buffer, &size) == -1)
        {
            break;
        }

        printf("Du skrev: %s\n", buffer);

        // Cut command up into words/args
        if (parseCommand(buffer, args) == 0)
        {
            continue;
        }

        



        debugPrintArgs(args);
    }
    free(buffer);
    printf("Exiting...\n");
}