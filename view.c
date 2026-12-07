#include "mp3.h"

void view_mp3(char *filename)
{
    FILE *fp = fopen(filename,"rb");
    if(fp == NULL)
    {
        printf("Error: Unable to open '%s'\n", filename);
        return;
    }
    char header[10];
    if(fread(header,1,10,fp) != 10)
    {
    printf("Unable to read Header \n");
    fclose(fp);
    return ;
    }

    /* check header ID3*/
    if(  header[0] != 'I' ||
         header[1] != 'D' ||
         header[2] != '3'   )
    {
        printf("INVALID mp3 file\n");
        fclose(fp);
        return;
    }

    /* Calculate ID3 tag size*/
    int size;
    size = ((unsigned char)header[6] << 21) |
       ((unsigned char)header[7] << 14) |
       ((unsigned char)header[8] << 7)  |
       (unsigned char)header[9];

    /* read frames*/
    fseek(fp,10,SEEK_SET);
    
    printf("\n----------- MP3 TAG DETAILS -----------\n");

    int processed = 0;
    while(processed < size)
    {
        char frame_header[10];
        if(fread(frame_header,1,10,fp) != 10)
        {
            printf("Unable to read the file header");
            fclose(fp);
            return ;
        }

        /* CHECK Padding*/
        if(frame_header[0] == '\0' && 
            frame_header[1] == '\0' &&
            frame_header[2] == '\0' &&
            frame_header[3] == '\0')
            {
                break;
            }

        int frame_size;
        frame_size = ((unsigned char)frame_header[4] << 24) |
             ((unsigned char)frame_header[5] << 16) |
             ((unsigned char)frame_header[6] << 8)  |
             (unsigned char)frame_header[7];

        if(frame_size <= 0)
        break;

        /*Read frame data*/
        char data[frame_size + 1];
        if(fread(data,1,frame_size,fp) != frame_size)
        {
            printf("Unable to read frame data\n");
            fclose(fp);
            return;
        }
        data[frame_size] = '\0';

        if(strncmp(frame_header,"TIT2",4)==0)
        printf("Title     : %s\n",data+1);
        else if(strncmp(frame_header,"TPE1",4)==0)
        printf("Artist    : %s\n",data+1);
        else if(strncmp(frame_header,"TALB",4)==0)
        printf("Album     : %s\n",data+1);
        else if(strncmp(frame_header,"TYER",4)==0)
        printf("Year      : %s\n",data+1);
        else if(strncmp(frame_header,"TCON",4)==0)
        printf("Genre     : %s\n",data+1);
        else if(strncmp(frame_header,"COMM",4)==0)
        {
            // for(int i = 0;i<frame_size;i++)
            // printf("%d ",(unsigned int)data[i]);
        printf("Comment   : %s\n",data+5);
        }

        processed = processed + 10 + frame_size;

    }

    printf("---------------------------------------\n");
    fclose(fp);
}
