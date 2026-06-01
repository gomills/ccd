#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "process_dump.h"

int parse_flags(int *n_columns, int argc, char *argv[]);

int main(int argc, char *argv[])
{
    // parse flags if any and gather necessary values
    int n_columns;
    if (argc == 1) // if no arguments received, fallback to the default values
    {
        n_columns = 8;
    }
    else // otherwise, parse flags and assign user input values
    {
        if (parse_flags(&n_columns, argc, argv) != 0)
        {
            exit(EXIT_FAILURE);
        }
    }

    // process the hex dump
    if (process_dump(n_columns) != 0)
    {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

// parse_flags parses flags. Only two flags are allowed:
//  -h for help, prints help instructions and exits the program
//  -c for columns count, which assigns the number of columns to the n_columns variable
int parse_flags(int *n_columns, int argc, char *argv[])
{
    char *argument;
    while (--argc > 0)
    {
        argument = *++argv;
        if (*argument != '-')
        {
            printf("ccd: pass only flags, not content like '%s'\n", argument);
            return 1;
        }

        switch ((*(argument + 1)))
        {
        case 'h':
            if ((*(argument + 2)) != '\0')
            {
                printf("ccd: unknown flag: '%s'\n", argument);
                return 1;
            }
            else
            {
                printf("ccd usage:\n\t-h: print help\n\t-c: number of columns (limit 9)\n\nExample: cat loremipsum.txt | ./ccd\n");
                exit(EXIT_SUCCESS);
            }
        case 'c':
            if ((*(argument + 2)) != '=')
            {
                printf("ccd: unknown flag: '%s'\n", argument);
                return 1;
            }
            else
            {
                if ((*(argument + 3)) == '\0')
                {
                    printf("ccd: columns count flag received no digit after flag -c\n");
                    return 1;
                }
                if (!isdigit((*(argument + 3))))
                {
                    printf("ccd: columns count flag received invalid digit: '%s'\n", (argument + 3));
                    return 1;
                }
                if ((*(argument + 4)) != '\0')
                {
                    printf("ccd: columns count flag received digit greater than 9\n");
                    return 1;
                }

                *n_columns = (*(argument + 3)) - '0';
            }
            return 0;
        default:
            printf("ccd: unknown flag '%s'\n", argument);
            return 1;
        }
    }
}