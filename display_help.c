#include <stdio.h>

void display_help(const char *prog_name)
{
    // Print the top boundary and main menu title
    printf("\n----------------------------------------------------------------------\n");
    printf("     MP3 TAG READER & EDITOR - GUIDE     \n");
    printf("----------------------------------------------------------------------\n");

    printf("Usage Modes:\n\n");

    // Print instructions for running View Mode
    printf("  View Mode:\n");
    printf("    %s -v <mp3_file>\n\n", prog_name);

    // Print instructions for all available Editing Options
    printf("  Editing Options:\n");
    printf("    %-7s : %s -e <mp3_file> -t <new_title>\n", "Title", prog_name);
    printf("    %-7s : %s -e <mp3_file> -A <new_artist>\n", "Artist", prog_name);
    printf("    %-7s : %s -e <mp3_file> -a <new_album>\n", "Album", prog_name);
    printf("    %-7s : %s -e <mp3_file> -y <new_year>\n", "Year", prog_name);
    printf("    %-7s : %s -e <mp3_file> -c <new_genre>\n", "Genre", prog_name);
    printf("    %-7s : %s -e <mp3_file> -C <new_comment>\n", "Comment", prog_name);
    printf("----------------------------------------------------------------------\n");
}
