#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "id3v2_reader.h"

// Step 1: Read ID3v2 header (skip 10 bytes)
Status read_id3v2_header(FILE *fp)
{
    unsigned char header[10];
    if (fread(header, 1, 10, fp) != 10)
    {
        printf("Error: Failed to read header.\n");
        return e_failure;
    }
    return e_success;
}

// Step 2: Read the six frames into metadata struct
Status read_id3v2_frames(FILE *fp, ID3v2Metadata *meta)
{
    char frame_id[5] = {0};
    unsigned char size_bytes[4];
    unsigned char flags[2];

    // Loop through 6 frames
    for (int i = 0; i < 6; i++)
    {
        if (fread(frame_id, 1, 4, fp) != 4) return e_failure;
        if (fread(size_bytes, 1, 4, fp) != 4) return e_failure;
        if (fread(flags, 1, 2, fp) != 2) return e_failure;

        // Convert big endian size to integer
        int size = (size_bytes[0] << 24) |
                   (size_bytes[1] << 16) |
                   (size_bytes[2] << 8)  |
                   (size_bytes[3]);

        // Allocate buffer for frame data
        if (size <= 0) continue;
        unsigned char *data = (unsigned char *)malloc(size);
        if (!data) return e_failure;

        fread(data, 1, size, fp);

        // Skip encoding byte (first byte of data)
        char *text = (char *)(data + 1);

        // Match frame IDs and copy into struct
        if (strcmp(frame_id, "TPE1") == 0) strncpy(meta->artist, text, sizeof(meta->artist)-1);
        else if (strcmp(frame_id, "TIT2") == 0) strncpy(meta->title, text, sizeof(meta->title)-1);
        else if (strcmp(frame_id, "TALB") == 0) strncpy(meta->album, text, sizeof(meta->album)-1);
        else if (strcmp(frame_id, "TYER") == 0) strncpy(meta->year, text, sizeof(meta->year)-1);
        else if (strcmp(frame_id, "COMM") == 0) strncpy(meta->comment, text, sizeof(meta->comment)-1);
        else if (strcmp(frame_id, "TCOM") == 0) strncpy(meta->comment, text, sizeof(meta->comment)-1);

        free(data);
    }

    return e_success;
}

// Step 3: Print all tags neatly
void view_tags(FILE *fp)
{
    ID3v2Metadata meta = {0};

    if (read_id3v2_header(fp) == e_failure) return;
    if (read_id3v2_frames(fp, &meta) == e_failure) return;

    printf("Artist : %s\n", meta.artist);
    printf("Title  : %s\n", meta.title);
    printf("Album  : %s\n", meta.album);
    printf("Year   : %s\n", meta.year);
    printf("Comment: %s\n", meta.comment);
}