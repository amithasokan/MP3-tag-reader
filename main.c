/*
Documentation
------------------------------------------------------------
Name : Amith Asokan
Student Id : 26018_258
Batch Id : 26018D
Start Date : 25/09/2026
End Date : 30/09/2026

Description          : -> The MP3 Tag Reader and Editor project is used to read and modify MP3 metadata information.
                       -> The project provides options to view and edit important MP3 metadata such as title, artist, album, year, genre/content and comment

view_mp3()           : -> Reads the MP3 file and displays the supported tag information.
                       -> Reads the frame ID, frame size, flags, encoding and tag data.

edit_mp3()           : -> Allows the user to modify the selected MP3 tag such as title, artist, album, year, genre/content or comment.
                       -> Creates a temporary MP3 file, copies the unchanged data and writes the updated tag information.

display_help()       : -> Displays the available commands and editing options.

convert_size_bytes() : -> Convert size bytes to little endian format
------------------------------------------------------------

File Used:
------------------------------------------------------------

main()             : -> Controls the main execution of the MP3 Tag Reader and Editor program.
                     -> Accepts command-line arguments and calls the required view or edit operation.

view.c             : -> Implements the view_mp3_tags() function to read and display MP3 tag information.
                     -> Reads the frame ID, frame size, flags, encoding and tag data from the MP3 file.
                    -> Displays the title, artist, album, year, genre/content and comment information.

edit.c             : -> Implements the edit_mp3_tags() function to modify the selected MP3 tag.
                     -> Creates a temporary file and copies the MP3 header and unchanged frames. -> Writes the modified frame with the new tag data and copies the remaining audio data.
                     -> Replaces the original MP3 file with the updated temporary file.

display.c          : -> Implements functions to display the help menu and operation details.
                     -> Displays the starting information for View and Edit operations.

mp3.h              : -> Contains the function declarations used by the project.
                     -> Provides declarations for viewing, editing and display functions.

------------------------------------------------------------

Sample View Output:
------------------------------------------------------------

============================================================
                     VIEW OPERATION
============================================================
File : sample.mp3
------------------------------------------------------------

Title          : Sunnysunny
Artist         : Yo Yo Honey Singh - [SongsPk.CC]
Album          : Yaariyan
Year           : 2013
Genre/Content  : Bollywood Music - [SongsPk.CC]
Comment        : eng
------------------------------------------------------------
                 TAGS DISPLAYED SUCCESSFULLY
============================================================


Sample Edit Operation:
------------------------------------------------------------

Command:

./a.out -e sample.mp3 -t My Song


Output:

============================================================
                     EDIT OPERATION
============================================================

File       : sample.mp3
Frame      : TIT2
New Value  : My Song

------------------------------------------------------------
                    UPDATING TAG...
------------------------------------------------------------
                    TAG UPDATED SUCCESSFULLY
============================================================
*/

#include <stdio.h>
#include <string.h>
#include "mp3.h"

// Entry point of the program
int main(int argc, char *argv[])
{
    // Check if the user ran the program without any command-line options
    if (argc < 2)
    {
        printf("\n-------------------------------------------------------------------\n");
        printf("Error : No arguments provided\n");
        printf("-------------------------------------------------------------------\n");
        return 1;
    }

    // Check if the user explicitly requested the help menu documentation manual
    if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "-help") == 0)
    {
        display_help(argv[0]);
        return 0;
    }

    // =========================================================================
    // VIEW OPERATION
    // =========================================================================
    if (strcmp(argv[1], "-v") == 0)
    {
        // Enforce safety guard: Make sure the target MP3 file name string was provided
        if (argc < 3)
        {
            printf("\n-------------------------------------------------------------------\n");
            printf("Error : Provide a sample mp3 file\n");
            printf("Usage:\n./a.out -v <mp3_file>\n");
            printf("-------------------------------------------------------------------\n");
            return 1;
        }
        // Enforce safety guard: Reject extra trailing configuration options in view mode
        if (argc > 3)
        {
            printf("\n-------------------------------------------------------------------\n");
            printf("Error : Invalid argument\n");
            printf("Usage:\n./a.out -v <mp3_file>\n");
            printf("-------------------------------------------------------------------\n");
            return 1;
        }

        // Output visual layout headers before executing file reading loops
        printf("\n-----------------------------------------\n");
        printf("        MP3 METADATA TAG DETAILS         \n");
        printf("-----------------------------------------\n");

        // Execute the backend view function and return its result code directly
        return view_mp3(argv[2]);
        return 0;
    }

    // =========================================================================
    // EDIT OPERATION
    // =========================================================================
    if (strcmp(argv[1], "-e") == 0)
    {
        // Enforce safety guard: Make sure file name, flag, and new text are all present
        if (argc < 5)
        {
            printf("\n-------------------------------------------------------------------\n");
            printf("Error : Not enough arguments provided\n");
            printf("-------------------------------------------------------------------\n");
            return 1;
        }

        // Pointer variable to hold the mapped 4-character ID3 spec layout code
        const char *frame_id = NULL;

        // Map human-readable CLI option flags straight to standard macro tags
        if (strcmp(argv[3], "-t") == 0)
        {
            frame_id = TAG_TITLE;
        }
        else if (strcmp(argv[3], "-A") == 0)
        {
            frame_id = TAG_ARTIST;
        }
        else if (strcmp(argv[3], "-a") == 0)
        {
            frame_id = TAG_ALBUM;
        }
        else if (strcmp(argv[3], "-c") == 0)
        {
            frame_id = TAG_GENRE;
        }
        else if (strcmp(argv[3], "-y") == 0)
        {
            frame_id = TAG_YEAR;
        }
        else if (strcmp(argv[3], "-C") == 0)
        {
            frame_id = TAG_COMMENT;
        }
        // Fallback catch block for typos or unsupported character tags (e.g., -x)
        else
        {
            printf("\n-------------------------------------------------------------------\n");
            printf("Error: Unsupported editing option flag '%s'\n", argv[3]);
            printf("-------------------------------------------------------------------\n");
            return 1;
        }

        // Execute unified file replacement edit engine and pass output status
        return edit_mp3(argv[2], frame_id, argv[4]);
    }

    // Fallback block to catch completely unknown operation identifiers (e.g., ./a.out -x)
    else
    {
        printf("\n-------------------------------------------------------------------\n");
        printf("INVALID OPERATION\n");
        printf("Use ./a.out-h or ./a.out-help to view the available operations\n");
        printf("-------------------------------------------------------------------\n");
        return 1;
    }
}
