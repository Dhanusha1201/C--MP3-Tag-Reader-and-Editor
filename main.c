/*Name : Dhanusha V */
/*Date : 23.8.2026 */
/*Description : Developed an MP3 Tag Reader and Editor using C to read, display, and modify ID3 metadata such as Title, Artist, Album, Year, Genre, and Comment.*/
               /*Implemented file handling, command-line arguments, and binary file operations to view and edit MP3 tags.*/
#include <stdio.h>
#include "mp3.h"

int main(int argc, char *argv[])
{
    if(argc < 3)
    {
        print_help();
        return 1;
    }

    if(strcmp(argv[1], "-v") == 0)
    {
        if(validate_mp3(argv[2]) == 0)
         {
            printf("Invalid file format\n");
            printf("Please provide an MP3 file.\n");
            printf("Example: ./a.out -v sample.mp3\n");
            return 1;
         }

        view_mp3(argv[2]);
    }

    else if(strcmp(argv[1], "-e") == 0)
    {
        if(argc < 6)
        {
            printf("Invalid edit argument\n");
            return 1;
        }

        if(strcmp(argv[2], "-t") != 0 &&
           strcmp(argv[2], "-a") != 0 &&
           strcmp(argv[2], "-A") != 0 &&
           strcmp(argv[2], "-y") != 0 &&
           strcmp(argv[2], "-g") != 0 &&
           strcmp(argv[2], "-c") != 0)
        {
            printf("Invalid edit operation\n");
            return 1;
        }

        if(validate_mp3(argv[4]) == 0 || validate_mp3(argv[5]) == 0)
         {
            printf("Invalid file format\n");
            printf("Input and output files must have .mp3 extension.\n");
            printf("Example:\n");
            printf("./a.out -e -t \"New Title\" sample.mp3 output.mp3\n");
            return 1;
         }

        edit_mp3(argv[2], argv[3], argv[4], argv[5]);
    }

    else
    {
        printf("Invalid operation\n");
        printf("Use -v for viewing or -e for editing\n");
    }

    return 0;
}