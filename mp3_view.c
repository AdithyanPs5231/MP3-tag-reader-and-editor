#include "mp3_header.h"
#include<stdlib.h>
void view(struct MP3 *mp3)
{
int i;
mp3->org_mp3_fptr=fopen(mp3->mp3_filename,"r");
fseek(mp3->org_mp3_fptr,10,SEEK_SET);  //skipping first 10 bytes
char buffer[20];
for(i=0;i<6;i++)
{
fread(buffer,4,1,mp3->org_mp3_fptr); //reading tag eg:TIT2
buffer[4]='\0';
tag_to_name(buffer);
printf("%-10s",tag_to_name(buffer));  //here we change TIT2 to artist likewise
print_tag_data(mp3->org_mp3_fptr);
}
}

void print_tag_data(FILE * org_mp3_fptr)
{
    int size;
char *content;
content=malloc(10*sizeof(char));
fread(&size,4,1,org_mp3_fptr);  //reading the frame size right after tag
toggle_endianess(&size);
fseek(org_mp3_fptr,3,SEEK_CUR); //skipping flag
content=realloc(content,size);  //reallocating memory to store the unknown number of character
fread(content,size-1,1,org_mp3_fptr);// reading content according to frame size
content[size-1]='\0';
printf("%s\n",content); //printing content
}
char *cmltag_name(char *tag)
{   
    if(strcmp(tag,"-a")==0)
    {
        tag="TPE1";
    }
    else if(strcmp(tag,"-t")==0)
    {
        tag="TIT2";
    }
    else if(strcmp(tag,"-A")==0)
    {
        tag="TALB";
    }
    else if(strcmp(tag,"-y")==0)
    {
        tag="TYER";
    }
    else if(strcmp(tag,"-c")==0)
    {
        tag="TCON";
    }
    else if(strcmp(tag,"-C")==0)
    {
        tag="COMM";
    }
    return tag;

}

char * tag_to_name(char * tag)
{
    if(strcmp(tag,"TPE1")==0)
    {
        tag="Artist";
    }
    else if(strcmp(tag,"TIT2")==0)
    {
        tag="Title";
    }
    else if(strcmp(tag,"TALB")==0)
    {
        tag="Album";
    }
    else if(strcmp(tag,"TYER")==0)
    {
        tag="Year";
    }
    else if(strcmp(tag,"TCON")==0)
    {
        tag="Content";
    }
    else if(strcmp(tag,"COMM")==0)
    {
        tag="Composer";
    }
    return tag;
}


