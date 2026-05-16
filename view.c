#include <stdio.h>
#include "view.h"

void print_usage(char *prog_name)
{
    printf("USAGE:\n");
    printf("To view please pass like:\n");
    printf("%s -v mp3filename\n", prog_name);

    printf("To edit please pass like:\n");
    printf("%s -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n", prog_name);

    printf("To get help pass like:\n");
    printf("%s --help\n", prog_name);
}
void print_help()
{
    printf("------------------ HELP MENU ------------------\n");
    printf("1. -v -> to view mp3 file contents\n");
    printf("2. -e -> to edit mp3 file contents\n");
    printf("   2.1 -t -> to edit song title\n");
    printf("   2.2 -a -> to edit artist name\n");
    printf("   2.3 -A -> to edit album name\n");
    printf("   2.4 -y -> to edit year\n");
    printf("   2.5 -m -> to edit content\n");
    printf("   2.6 -c -> to edit comment\n");
    printf("-----------------------------------------------\n");
}

    


     