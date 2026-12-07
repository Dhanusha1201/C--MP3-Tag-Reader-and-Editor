#include "mp3.h"

int validate_mp3(char *filename)
{
    int len = strlen(filename);

    if(len < 4)
        return 0;

    if(strcmp(filename + len - 4, ".mp3") == 0)
        return 1;

    return 0;
}