#include "mp3_header.h"
#include<stdlib.h>
#include<string.h>
void edit(struct MP3 *mp3)
{
    int len,i;
    int size;
    char *content;
    content=malloc(10);
    mp3->org_mp3_fptr=fopen("sample.mp3","r");
    mp3->dup_mp3_fptr=fopen("duplicatae.mp3","w"); //creating duplicate file to copy and rename
    char buffer[10];
    fread(buffer,1,10,mp3->org_mp3_fptr); //first 10 bytes is copied
    fwrite(buffer,1,10,mp3->dup_mp3_fptr);
    for(i=0;i<6;i++)
    {
    fread(buffer,4,1,mp3->org_mp3_fptr); //tag is copied 
    buffer[4]='\0';
    char buffer_3[3];
    fwrite(buffer,4,1,mp3->dup_mp3_fptr);// tag is copied
   
    if(strcmp(buffer,cmltag_name(mp3->option))==0)  //this function change the tag into TIT2 likewise
    {                                               //and check is the tag same with given in the input
        len=strlen(mp3->new);
        fread(&size,4,1,mp3->org_mp3_fptr); //reading frame size and flag bytes
        fread(buffer_3,3,1,mp3->org_mp3_fptr);
        toggle_endianess(&size);                    //changing endianess to use the number
        fseek(mp3->org_mp3_fptr,size-1,SEEK_CUR); //skipping content in original mp3  
        len++;
        toggle_endianess(&len);
        fwrite(&len,4,1,mp3->dup_mp3_fptr); //writing new frame size flag and content
        fwrite(buffer_3,3,1,mp3->dup_mp3_fptr);
        toggle_endianess(&len);
        fwrite(mp3->new,len-1,1,mp3->dup_mp3_fptr);
    }
    else
    {
        fread(&size,4,1,mp3->org_mp3_fptr);
        len=size;
        toggle_endianess(&len);
        content=realloc(content,len*sizeof(char));  //reallocating the memory to store the new name
        fwrite(&size,4,1,mp3->dup_mp3_fptr);
        fread(buffer_3,3,1,mp3->org_mp3_fptr);
        fwrite(buffer_3,3,1,mp3->dup_mp3_fptr);
        fread(content,len-1,1,mp3->org_mp3_fptr);
        fwrite(content,len-1,1,mp3->dup_mp3_fptr);

    }
    }
    char ch;
    while(fread(&ch,1,1,mp3->org_mp3_fptr)!=0) //copying the remaining bytes one by one
    {
        fwrite(&ch,1,1,mp3->dup_mp3_fptr);
    }
    rename("duplicatae.mp3",mp3->mp3_filename);
    printf("\nSuccessfully Edited..\n");
    printf("\n%s is replaced with %s",tag_to_name(cmltag_name(mp3->option)),mp3->new);
    
}

