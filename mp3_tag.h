#ifndef MP3_TAG_H
#define MP3_TAG_H

#include <stdio.h>

int read_id3v1(FILE *fp);
int read_id3v2(FILE *fp);
void read_frames(FILE *fp, int tag_size);

#endif