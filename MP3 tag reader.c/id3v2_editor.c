#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"

// Function to edit a tag in MP3 file
Status edit_tag(const char *tag_option, const char *new_value, const char *filename)
{
    // Step 1: Open original MP3 file in read mode
    FILE *sample = fopen(filename, "rb");
    if (!sample)
    {
        perror("Cannot open sample file");
        return e_failure;
    }

    // Step 2: Create a temporary file in write mode
    FILE *temp = fopen("temp.mp3", "wb");
    if (!temp)
    {
        perror("Cannot create temp file");
        fclose(sample);
        return e_failure;
    }

    // Step 3: Copy the 10-byte header from sample to temp
    unsigned char header[10];
    if (fread(header, 1, 10, sample) != 10)
    {
        printf("Error: Failed to read header.\n");
        fclose(sample);
        fclose(temp);
        return e_failure;
    }
    fwrite(header, 1, 10, temp);

    // Step 4: Loop through frames until padding or EOF
    char frame_id[5] = {0};
    unsigned char size_bytes[4];
    unsigned char flags[2];

    while (fread(frame_id, 1, 4, sample) == 4)
    {
        // Stop if padding (all zeros)
        if (frame_id[0] == 0) break;

        if (fread(size_bytes, 1, 4, sample) != 4) break;
        if (fread(flags, 1, 2, sample) != 2) break;

        int size = (size_bytes[0] << 24) |
                   (size_bytes[1] << 16) |
                   (size_bytes[2] << 8)  |
                   (size_bytes[3]);

        int should_edit = 0;

        // Match tag option with frame ID
        if (strcmp(tag_option, "-a") == 0 && strcmp(frame_id, "TPE1") == 0) should_edit = 1;
        else if (strcmp(tag_option, "-A") == 0 && strcmp(frame_id, "TALB") == 0) should_edit = 1;
        else if (strcmp(tag_option, "-y") == 0 &&
                (strcmp(frame_id, "TYER") == 0 || strcmp(frame_id, "TDRC") == 0)) should_edit = 1;
        else if (strcmp(tag_option, "-c") == 0 && strcmp(frame_id, "TCOM") == 0) should_edit = 1;
        else if (strcmp(tag_option, "-t") == 0 && strcmp(frame_id, "TIT2") == 0) should_edit = 1;
        else if (strcmp(tag_option, "-m") == 0 && strcmp(frame_id, "COMM") == 0) should_edit = 1;

        if (should_edit)
        {
            // Write frame ID
            fwrite(frame_id, 1, 4, temp);

            // New size (+1 for encoding byte)
            int new_size = strlen(new_value) + 1;
            unsigned char new_size_bytes[4] = {
                (new_size >> 24) & 0xFF,
                (new_size >> 16) & 0xFF,
                (new_size >> 8) & 0xFF,
                new_size & 0xFF
            };
            fwrite(new_size_bytes, 1, 4, temp);

            // Write flags unchanged
            fwrite(flags, 1, 2, temp);

            // Write new data (encoding byte + string)
            fputc(0x00, temp); // ISO-8859-1 encoding
            fwrite(new_value, 1, strlen(new_value), temp);

            // Skip old data in sample
            fseek(sample, size, SEEK_CUR);
        }
        else
        {
            // Copy frame unchanged
            fwrite(frame_id, 1, 4, temp);
            fwrite(size_bytes, 1, 4, temp);
            fwrite(flags, 1, 2, temp);

            if (size > 0)
            {
                unsigned char *data = malloc(size);
                if (data)
                {
                    fread(data, 1, size, sample);
                    fwrite(data, 1, size, temp);
                    free(data);
                }
                else
                {
                    printf("Memory allocation failed.\n");
                    fclose(sample);
                    fclose(temp);
                    return e_failure;
                }
            }
        }
    }

    // Step 5: Close both files
    fclose(sample);
    fclose(temp);

    // Step 6: Replace original file with temp
    remove(filename);
    rename("temp.mp3", filename);

    printf("Tag updated successfully!\n");
    return e_success;
}