#include "mp3.h"

void print_help()
{
    printf("\n");
    printf("=========================================\n");
    printf("           MP3 TAG READER                \n");
    printf("=========================================\n");

    printf("\nVIEW MP3 TAGS:\n");
    printf("  ./a.out -v sample.mp3\n");

    printf("\nEDIT MP3 TAGS:\n");
    printf("  ./a.out -e -t   \"New Title\"    sample.mp3 output.mp3\n");
    printf("  ./a.out -e -a   \"New Artist\"   sample.mp3 output.mp3\n");
    printf("  ./a.out -e -A   \"New Album\"    sample.mp3 output.mp3\n");
    printf("  ./a.out -e -y   \"New Year\"     sample.mp3 output.mp3\n");
    printf("  ./a.out -e -g   \"New Gener\"   sample.mp3 output.mp3\n");
    printf("  ./a.out -e -c   \"New Comment\"  sample.mp3 output.mp3\n");

    printf("\nOPTIONS:\n");
    printf("  -v    View MP3 tags\n");
    printf("  -e    Edit MP3 tags\n");
    printf("  -t    Title\n");
    printf("  -a    Artist\n");
    printf("  -A    Album\n");
    printf("  -y    Year\n");
    printf("  -g    Genre\n");
    printf("  -c    Comment\n");

    printf("\n=========================================\n");
}