#ifndef MP3_H
#define MP3_H

#include <stdio.h>

// 1. The Macro Definitions (What you selected!)
#define TAG_TITLE "TIT2"
#define TAG_ARTIST "TPE1"
#define TAG_ALBUM "TALB"
#define TAG_YEAR "TYER"
#define TAG_GENRE "TCON"
#define TAG_COMMENT "COMM"

// 2. Function Declarations (Tells main.c these functions exist elsewhere)
void display_help(const char *prog_name);
int view_mp3(const char *file_name);
int edit_mp3(const char *file_name, const char *selected_id, const char *new_text);

// 3. Endianness Utility Function
unsigned int convert_size_bytes(unsigned char *bytes);

#endif
