#ifndef MP3_H
#define MP3_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

void view_mp3(char *filename);
void edit_mp3(char *option, char *new_value, char *input, char *output);
void print_help();
int validate_mp3(char *filename);

#endif