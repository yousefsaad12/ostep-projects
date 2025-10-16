#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 512

// This function handles reading from standard input (stdin)
// e.g., when you run: cat file.txt | ./wgrep word
// It keeps reading line by line until EOF (end of file).
void wgrepReading(char *target)
{
    char buffer[BUFFER_SIZE];

    // Keep reading all lines from stdin, not just one.
    // (Previously you used fgets() once, so it only read the first line —
    // that’s why test 4 failed.)
    while (fgets(buffer, BUFFER_SIZE, stdin) != NULL)
    {
        // strstr() checks if the target word exists in the current line.
        if (strstr(buffer, target) != NULL)
            printf("%s", buffer); // Print the full matching line.
    }
}

int main(int argc, char *argv[])
{
    // If no arguments are passed -> show usage message and exit.
    // Exit code 1 means “error occurred” (used in test validation).
    if (argc == 1)
    {
        printf("wgrep: searchterm [file ...]\n");
        exit(1);
    }

    char *target = argv[1]; // The word we’re searching for

    // Case 1: Only a search term provided, so read from standard input
    // (like: cat test.txt | ./wgrep foo)
    if (argc == 2)
    {
        wgrepReading(target);
        return 0; // Exit normally after reading from stdin
    }

    // Case 2: One or more files are provided
    // Example: ./wgrep foo file1.txt file2.txt
    for (int fileNumbers = 2; fileNumbers < argc; fileNumbers++)
    {
        FILE *file = fopen(argv[fileNumbers], "r");

        // If file cannot be opened, print error and exit (exit code 1)
        if (file == NULL)
        {
            printf("wgrep: cannot open file\n");
            exit(1);
        }

        size_t bufSize = 0;
        char *buffer = NULL;

        // getline() dynamically allocates memory for the line if needed.
        // It reads until newline or EOF and updates bufSize automatically.
        while (getline(&buffer, &bufSize, file) != -1)
        {
            if (strstr(buffer, target) != NULL)
                printf("%s", buffer);
        }

        // Free memory allocated by getline() => i forget to make this
        free(buffer);
        fclose(file); // Always close the file after finishing  => i forget to make this
    }

    return 0; // Program finished successfully
}
