#include <stdio.h>
#include <string.h>
#include "common.h"
#include "id3v2_reader.h"
#include "id3v2_editor.h"
// Function to validate command line arguments

Status validate_args(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Error: Not enough arguments.\n");
        printf("Use -h for help.\n");
        return e_failure;
    }

    if (strcmp(argv[1], "-v") == 0)
    {
        // View mode requires: ./a.out -v <file.mp3>
        if (argc != 3)
        {
            printf("Error: Wrong number of arguments for -v mode.\n");
            printf("Usage: %s -v <file.mp3>\n", argv[0]);
            return e_failure;
        }
    }
    else if (strcmp(argv[1], "-e") == 0)
    {
        // Edit mode requires: ./a.out -e <tag_option> <new_value> <file.mp3>
        if (argc != 5)
        {
            printf("Error: Wrong number of arguments for -e mode.\n");
            printf("Usage: %s -e <-a|-A|-y|-c|-t|-m> <new_value> <file.mp3>\n", argv[0]);
            return e_failure;
        }

        // Validate tag option
        if (!(strcmp(argv[2], "-a") == 0 ||
              strcmp(argv[2], "-A") == 0 ||
              strcmp(argv[2], "-y") == 0 ||
              strcmp(argv[2], "-c") == 0 ||
              strcmp(argv[2], "-t") == 0 ||
              strcmp(argv[2], "-m") == 0))
        {
            printf("Error: Invalid tag option %s.\n", argv[2]);
            printf("Valid options: -a, -A, -y, -c, -t, -m\n");
            return e_failure;
        }
    }
    else if (strcmp(argv[1], "-h") == 0)
    {
        // Help mode requires: ./a.out -h
        if (argc != 2)
        {
            printf("Error: Wrong number of arguments for help mode.\n");
            return e_failure;
        }
    }
    else
    {
        printf("Error: Invalid mode %s.\n", argv[1]);
        printf("Valid modes: -v, -e, -h\n");
        return e_failure;
    }

    return e_success;
}

int main(int argc, char *argv[])
{
    // Step 1: Validate all command line arguments
    if (validate_args(argc, argv) == e_failure)
    {
        return 1;
    }

    // Step 2: Check which mode user requested
    if (strcmp(argv[1], "-v") == 0)
    {
        FILE *fp = fopen(argv[2], "rb"); // file is now argv[2]
        if (!fp)
        {
            perror("Cannot open file");
            return 1;
        }

        view_tags(fp);
        fclose(fp);
    }
    else if (strcmp(argv[1], "-e") == 0)
    {
        if (edit_tag(argv[2], argv[3], argv[4]) == e_failure)
        {
            printf("Failed to edit tag.\n");
        }
    }
    else if (strcmp(argv[1], "-h") == 0)
    {
        printf("Usage:\n");
        printf("  %s -v <file.mp3>                      View tags\n", argv[0]);
        printf("  %s -e <-a|-A|-y|-c|-t|-m> <new_value> <file.mp3>  Edit tag\n", argv[0]);
        printf("  %s -h                                 Help menu\n", argv[0]);

        printf("\nTags:\n");
        printf("  -a : Artist\n");
        printf("  -A : Album\n");
        printf("  -y : Year\n");
        printf("  -c : Composer\n");
        printf("  -t : Title\n");
        printf("  -m : Comment\n");
    }

    return 0;
}