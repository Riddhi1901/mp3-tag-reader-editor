/* Project Name : MP3 Tag Reader 
   Student Name : Riddhi Shitole 
   Date : 05/03/2026
   Batch - 24035F_036*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "mp3_tag.h"
#include "view.h"

int main (int argc, char *argv[])
{
    if (argc == 1)
    {
        printf("-----------------------------------------------\n");
        printf("ERROR : %s : INVALID ARGUMENTS\n",argv[0]);
        print_usage(argv[0]);
        printf("-----------------------------------------------\n");
        return 0;
    }
    if (strcmp(argv[1], "-help") == 0)
    {
        print_help();
        return 0;
    }
    if (strcmp(argv[1],"-v") == 0)
    {
        if (argc != 3)
        {
            printf("ERROR : Invalid arguments for view\n");
            print_usage(argv[0]);
            return 0;
        }
        FILE *fp = fopen(argv[2], "rb");
        if(!fp)
        {
            printf("ERROR : Unable to open file %s\n",argv[2]);
            return 0;
        }
        printf("-----------------------------------------------\n");
        printf("MP3 TAG READER\n");
        printf("-----------------------------------------------\n");

        read_id3v2(fp);
        read_id3v1(fp);

        printf("-----------------------------------------------\n");

        fclose(fp);
        return 0;
    }
    printf("-----------------------------------------------\n");
    printf("ERROR : %s : INVALID ARGUMENTS\n",argv[0]);
    print_usage(argv[0]);
    printf("-----------------------------------------------\n");

    return 0;
}
