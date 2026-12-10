#include <stdio.h>
#include <string.h>
#include "mp3.h"

int view_mp3(const char *file_name)
{
    // Validate file extension
    if (strstr(file_name, ".mp3") == NULL)
    {
        printf("Error: File '%s' is not a valid MP3 file.\n", file_name);
        return 1;
    }

    // Open file in binary read mode
    FILE *file = fopen(file_name, "rb");

    // Check if file opened successfully
    if (file == NULL)
    {
        printf("Error: Could not open file %s\n", file_name);
        return 1;
    }

    // Skip the 10-byte global header
    fseek(file, 10, SEEK_SET);

    // Loop through all 6 metadata frames
    for (int i = 0; i < 6; i++)
    {
        char frame_id[5] = {0};
        unsigned char size_bytes[4];
        unsigned int frame_size = 0;
        char flags[2];
        char encoding_byte;

        // Read 4-character frame ID
        if (fread(frame_id, 1, 4, file) != 4)
        {
            break;
        }
        // Read 4 size bytes
        fread(size_bytes, 1, 4, file);
        frame_size = convert_size_bytes(size_bytes);

        // Read 2 flag bytes
        fread(flags, 1, 2, file);

        // Read 1 text encoding byte
        fread(&encoding_byte, 1, 1, file);

        // Calculate length of the text string
        unsigned int text_length = frame_size - 1;
        char text_buffer[100] = {0};

        // Cap length at 99 to prevent buffer overflow
        if (text_length > 99)
        {
            text_length = 99;
        }
        // Read the actual text string metadata
        fread(text_buffer, 1, text_length, file);
        text_buffer[text_length] = '\0';
        char *label = "Unknown Tag";

        // Match frame ID to its human-readable label
        if (strcmp(frame_id, TAG_TITLE) == 0)
            label = "Title";
        else if (strcmp(frame_id, TAG_ARTIST) == 0)
            label = "Artist";
        else if (strcmp(frame_id, TAG_ALBUM) == 0)
            label = "Album";
        else if (strcmp(frame_id, TAG_YEAR) == 0)
            label = "Year";
        else if (strcmp(frame_id, TAG_GENRE) == 0)
            label = "Genre";
        else if (strcmp(frame_id, TAG_COMMENT) == 0)
            label = "Comment";

        // Print aligned label and text metadata
        printf("%-7s : %s\n", label, text_buffer);
    }

    // Close the file stream cleanly
    fclose(file);
    return 0;
}