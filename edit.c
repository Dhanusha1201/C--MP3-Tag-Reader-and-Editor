#include "mp3.h"
#include<stdio.h>

// void edit_mp3(char *option,char *input,char *output)
void edit_mp3(char *option, char *new_value, char *input, char *output)
{
    FILE *src = fopen(input,"rb");
    if(src == NULL)
    {
        printf("Unable to open IP file\n");
        return;
    }
    FILE *dest = fopen(output,"wb");
    if(dest == NULL)
    {
        printf("Unable to create output file\n");
        fclose(src);
        return;
    }
    
    char target[5];
    if(strcmp(option,"-t") == 0)
    strcpy(target,"TIT2");
    else if(strcmp(option,"-a") == 0)
    strcpy(target,"TPE1");
    else if(strcmp(option,"-A") == 0)
    strcpy(target,"TALB");
    else if(strcmp(option,"-y") == 0)
    strcpy(target,"TYER");
    else if(strcmp(option,"-g") == 0)
    strcpy(target,"TCON");
    else if(strcmp(option,"-c") == 0)
    strcpy(target,"COMM");
    else
    {
        printf("Invalid edit operation\n");
        return;
    }


    char header[10];
    if(fread(header,1,10,src) != 10)
    {
        printf("Unable to read ID3 header\n");
        fclose(src);
        fclose(dest);
        return;
    }
    fwrite(header,1,10,dest);

    int tag_size;
    tag_size = ((unsigned char)header[6] << 21) |
                ((unsigned char)header[7] << 14) |
                ((unsigned char)header[8] << 7) |
                (unsigned char)header[9];
 
    int processed = 0;
    while(processed < tag_size)
    {
        char frame_header[10];
        if(fread(frame_header,1,10,src) != 10)
        {
            printf("Unable to read frame header\n");
            fclose(src);
            fclose(dest);
            return;
        }
        if(frame_header[0] == '\0' &&
            frame_header[1] == '\0' &&
            frame_header[2] == '\0' &&
            frame_header[3] == '\0')
            {
                fwrite(frame_header,1,10,dest);
                processed = processed + 10;
                char ch;
                while(processed < tag_size)
                {
                    if(fread(&ch,1,1,src) != 1)
                    break;

                    fwrite(&ch,1,1,dest);
                    processed++;
                }
                break;
            }

        int frame_size;
        frame_size = ((unsigned char)frame_header[4] << 24) |
                    ((unsigned char)frame_header[5] << 16) |
                    ((unsigned char)frame_header[6] << 8) |
                    (unsigned char)frame_header[7];

        if(frame_size <= 0)
        break;

        char data[frame_size+1];

        if(fread(data,1,frame_size,src) != frame_size)
        {
            printf("Unable to read frame data\n");
            fclose(src);
            fclose(dest);
            return;
        }

        data[frame_size] = '\0';

        if(strncmp(frame_header,target,4) == 0)
        {
            int new_length = strlen(new_value);
            int new_data_size ;

            if(strcmp(option,"-c") == 0)
                new_data_size = 5 + new_length;
            else
                new_data_size = 1 + new_length;
            
            if(new_data_size > frame_size)
            {
                printf("Error: New value is longer than the existing tag\n");
                fclose(src);
                fclose(dest);
                return;
            }
            
            fwrite(frame_header,1,10,dest);

            if(strcmp(option,"-c") == 0)
            {
                fwrite(data,1,5,dest);
                fwrite(new_value,1,new_length,dest);
            }
            else
            {
                char encoder = data[0];

                fwrite(&encoder,1,1,dest);
                fwrite(new_value,1,new_length,dest);
            }
            
            for(int i = new_data_size; i < frame_size; i++)
                fputc('\0',dest);

        }
        else
        {
            fwrite(frame_header, 1, 10, dest);
            fwrite(data, 1, frame_size, dest);  
        }


        processed = processed + 10 + frame_size;

    }
    char ch;

    while(fread(&ch, 1, 1, src) == 1)
    {
        fwrite(&ch, 1, 1, dest);
    }


    fclose(src);
    fclose(dest);
}