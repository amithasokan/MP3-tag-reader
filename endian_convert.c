#include <stdio.h>
#include "mp3.h"

// Converts 4 big-endian size bytes into a single integer value
unsigned int convert_size_bytes(unsigned char *bytes)
{
   // Shift each isolated byte to its correct position and add them together using bitwise OR
   return bytes[0] << 24 | bytes[1] << 16 | bytes[2] << 8 | bytes[3];
}