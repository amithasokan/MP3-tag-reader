#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mp3.h"

int edit_mp3(const char *file_name, const char *selected_id, const char *new_text)
{
    // Validate file extension
    if (strstr(file_name, ".mp3") == NULL)
    {
        printf("Error: File '%s' is not a valid MP3 file.\n", file_name);
        return 1;
    }
    // Open source file and create temporary file
    FILE *src = fopen(file_name, "rb");
    FILE *tmp = fopen("temp.mp3", "wb");
    // Check if source file opened successfully
    if (src == NULL)
    {
        printf("Error: Failed to open source file: %s\n", file_name);
        return 1;
    }

    // Check if temporary file opened successfully
    if (tmp == NULL)
    {
        printf("Error: System blocked creation of temp.mp3!\n");
        fclose(src);
        return 1;
    }

    // Read 10-byte global header
    char global_header[10];
    if (fread(global_header, 1, 10, src) != 10)
    {
        printf("Error: Failed to read ID3 global header.\n");
        fclose(src);
        fclose(tmp);
        return 1;
    }
    // Copy global header to temp file
    fwrite(global_header, 1, 10, tmp);

    // Loop through all 6 metadata frames
    for (int i = 0; i < 6; i++)
    {
        char frame_id[5] = {0};
        unsigned char size_bytes[4];
        char flags[2];

        // Read current frame header components
        if (fread(frame_id, 1, 4, src) != 4)
            break;
        fread(size_bytes, 1, 4, src);
        fread(flags, 1, 2, src);

        // Convert big-endian size bytes to integer
        unsigned int old_data_size = convert_size_bytes(size_bytes);

        // CASE A: This is the frame target to edit
        if (strcmp(frame_id, selected_id) == 0)
        {
            // Write frame ID
            fwrite(frame_id, 1, 4, tmp);

            // Calculate new text frame data size (+1 for encoding byte)
            unsigned int new_data_size = strlen(new_text) + 1;
            unsigned char new_size_bytes[4];
            // Convert new size integer back to 4 big-endian bytes
            new_size_bytes[0] = (new_data_size >> 24) & 0xFF;
            new_size_bytes[1] = (new_data_size >> 16) & 0xFF;
            new_size_bytes[2] = (new_data_size >> 8) & 0xFF;
            new_size_bytes[3] = new_data_size & 0xFF;

            // Write new size and original flags
            fwrite(new_size_bytes, 1, 4, tmp);
            fwrite(flags, 1, 2, tmp);

            // Write text encoding flag (0x00 for ISO)
            char encoding_byte = 0x00;
            fwrite(&encoding_byte, 1, 1, tmp);

            // Write new text string payload
            fwrite(new_text, 1, strlen(new_text), tmp);

            // Skip over the old text payload in original file
            fseek(src, old_data_size, SEEK_CUR);
        }
        // CASE B: Untouched frame, copy it perfectly
        else
        {
            // Copy original frame header
            fwrite(frame_id, 1, 4, tmp);
            fwrite(size_bytes, 1, 4, tmp);
            fwrite(flags, 1, 2, tmp);

            // Allocate buffer to hold untouched text string
            char *data_buffer = malloc(old_data_size);
            if (data_buffer == NULL)
            {
                printf("Error: Out of memory allocation\n");
                fclose(src);
                fclose(tmp);
                return 1;
            }
            // Read old text and mirror it to temp file
            fread(data_buffer, 1, old_data_size, src);
            fwrite(data_buffer, 1, old_data_size, tmp);
            // Release memory buffer to avoid leaks
            free(data_buffer);
        }
    }

    // Copy remaining raw audio data stream
    char stream_buffer[65536];
    size_t bytes_read;
    while ((bytes_read = fread(stream_buffer, 1, sizeof(stream_buffer), src)) > 0)
    {
        fwrite(stream_buffer, 1, bytes_read, tmp);
    }

    // Close both files securely
    fclose(src);
    fclose(tmp);

    // Delete the original out-of-date file
    if (remove(file_name) != 0)
    {
        printf("Error: Could not clear old audio file permissions.\n");
        return 1;
    }
    // Rename temporary file to original filename to complete swap
    if (rename("temp.mp3", file_name) != 0)
    {
        printf("Error: Critical fail renaming temp file data storage.\n");
        return 1;
    }

    // Print confirmation and exit
    printf("Success! Metadata field updated successfully.\n");
    return 0;
}
