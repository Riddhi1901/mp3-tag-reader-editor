#include <stdio.h>
#include <string.h>
#include "mp3_tag.h"

int read_id3v1(FILE *fp)
{
    char buffer[128];

    fseek(fp, -128, SEEK_END);

    if (fread(buffer, 1, 128, fp) != 128)
        return 0;

    if (strncmp(buffer, "TAG", 3) != 0)
    {
        printf("ID3v1 tag not found\n");
        return 0;
    }

    printf("ID3v1 Tag Found\n");
    printf("Title  : %.30s\n", buffer + 3);
    printf("Artist : %.30s\n", buffer + 33);
    printf("Album  : %.30s\n", buffer + 63);
    printf("Year   : %.4s\n", buffer + 93);
    printf("Comment: %.30s\n", buffer + 97);

    return 1;
}

int read_id3v2(FILE *fp)
{
    char header[10];

    rewind(fp);

    if (fread(header, 1, 10, fp) != 10)
        return 0;

    if (strncmp(header, "ID3", 3) != 0)
    {
        printf("ID3v2 tag not found\n");
        return 0;
    }

    printf("ID3v2.%d.%d detected\n", header[3], header[4]);

    int tag_size =
        ((header[6] & 0x7F) << 21) |
        ((header[7] & 0x7F) << 14) |
        ((header[8] & 0x7F) << 7)  |
        (header[9] & 0x7F);

    read_frames(fp, tag_size);

    return 1;
}

void read_frames(FILE *fp, int tag_size)
{
    char frame_header[10];
    char frame_id[5];
    int frame_size;

    while (ftell(fp) < tag_size + 10)
    {
        if (fread(frame_header, 1, 10, fp) != 10)
            break;

        strncpy(frame_id, frame_header, 4);
        frame_id[4] = '\0';

        frame_size =
            (frame_header[4] << 24) |
            (frame_header[5] << 16) |
            (frame_header[6] << 8)  |
            (frame_header[7]);

        if (frame_size <= 0)
            break;

        char data[frame_size];
        fread(data, 1, frame_size, fp);

        if (strcmp(frame_id, "TIT2") == 0)
            printf("Title  : %s\n", data + 1);
        else if (strcmp(frame_id, "TPE1") == 0)
            printf("Artist : %s\n", data + 1);
        else if (strcmp(frame_id, "TALB") == 0)
            printf("Album  : %s\n", data + 1);
        else if (strcmp(frame_id, "TYER") == 0)
            printf("Year   : %s\n", data + 1);
    }
}