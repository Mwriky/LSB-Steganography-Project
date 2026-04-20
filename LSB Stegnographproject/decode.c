#include <stdio.h>
#include<string.h>
#include "common.h"
#include "decode.h"
#include "types.h"

/* Validate command line arguments for decoding */
Status read_and_validate_decode_args(char* argv[],DecodeInfo *decInfo)
{
     // Check whether input file is BMP format
   if(strstr(argv[2],".bmp")==NULL)
    {
        printf("Picture file invalid format\n");
        return e_failure;
    }
    // Store stego image file name
    decInfo->stego_image_fname=argv[2];

    if(argv[3]!=NULL)
    {
        char temp[100];
        // If output file name is provided
        strcpy(temp,argv[3]);
        // Remove extension if present
        strtok(temp,".");
        // Store base name into structure
        strcpy(decInfo->secret_file_name,temp);
    }
    else{
        // Default output file name
        strcpy(decInfo->secret_file_name,"output");
    }
    printf("secret file name-->%s\n",decInfo->secret_file_name);
    return e_success;
}

/* Open stego image file in read mode */
Status open_files_decode(DecodeInfo *decInfo)
{
      // Open image in binary read mode
    decInfo->fptr_stego_image=fopen(decInfo->stego_image_fname,"rb");

     // Check if file opened successfully
    if(decInfo->fptr_stego_image==NULL)
    {
        perror("fopen");
        fprintf(stderr,"ERROR: unable to open file %s\n",decInfo->stego_image_fname);
        return e_failure;
    }
    return e_success;

}

/* Decode one byte from 8 LSB bits */
int decode_byte_from_lsb(char *arr)
{
    int result=0;
    for(int i=0;i<8;i++)
    {
        // Extract LSB from each byte
        char res=arr[i] &1;

        // Place bit in correct position
        result= result | (res<<i);
    }
    return result;
}

/* Decode given number of characters from image and compare */
Status decode_data_from_image(const char *data, int size, FILE *fptr_stego_image)
{
    char magic_string[size+1];
    char arr[8];
    for(int i=0;i<size;i++)
    {
          // Read 8 bytes from image
        if(fread(arr,8,1,fptr_stego_image)!=1)
            return e_failure;

        // Decode one character
       magic_string[i]= decode_byte_from_lsb(arr);
    }
    // Null terminate string
    magic_string[size]='\0';


    // Compare decoded string with original magic string
    if(strcmp(magic_string,data)==0)
    {
        printf("Decoded magic string-->%s\n",magic_string);
        return e_success;
    }
    return e_failure;
}

 /* Decode and verify magic string */
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    return decode_data_from_image(magic_string,strlen(magic_string),decInfo->fptr_stego_image);
}

/* Decode extension size (stored as 32 bits) */
Status decode_secret_file_extension_size(DecodeInfo *decInfo)
{
    char arr[32];
    // Read 32 bytes (LSB encoded integer)
    fread(arr,32,1,decInfo->fptr_stego_image);
     // Decode integer from LSB
    decInfo->secret_file_extn_size=decode_integer_from_lsb(arr);
    printf("secret file ext size-->%d\n",decInfo->secret_file_extn_size);
    return e_success;
}
/* Decode 32-bit integer from LSB */
int decode_integer_from_lsb(char *arr)
{
    int result=0;
    for(int i=0;i<32;i++)
    {
         // Extract LSB
        int res=arr[i] &1;

        // Store bit at correct position
        result= result | (res<<i);
    }
    return result;

}

/* Decode secret file extension */
Status decode_secret_file_extn( DecodeInfo *decInfo)
{
    char secret_extn[decInfo->secret_file_extn_size+1];
    char arr[8];
    for(int i=0;i<decInfo->secret_file_extn_size;i++)
    {
        // Read 8 bytes
        if(fread(arr,8,1,
            decInfo->fptr_stego_image)!=1)
            return e_failure;

         // Decode character
        secret_extn[i]=decode_byte_from_lsb(arr);
    }
     // Null terminate extension
    secret_extn[decInfo->secret_file_extn_size]='\0';

     // Append extension to file name
    strcat(decInfo->secret_file_name,secret_extn);
    printf("secret file name-->%s\n",decInfo->secret_file_name);
    return e_success;
}

/* Decode size of secret data */
Status decode_data_size(DecodeInfo *decInfo)
{
    char arr[32];
    // Read 32 bytes from image
    if(fread(arr,32,1,decInfo->fptr_stego_image)!=1)
        return e_failure;
    // Decode integer
    decInfo->size_secret_data=decode_integer_from_lsb(arr);
    printf("size of secret data-->%d\n",decInfo->size_secret_data);

}


/* Decode secret data and write into output file */
Status decode_string_from_lsb(DecodeInfo *decInfo)
{
    char arr[8];
    char ch;
    for(int i=0;i<decInfo->size_secret_data;i++)
    {
        // Read 8 bytes from image
        if(fread(arr,8,1,decInfo->fptr_stego_image)!=1)
            return e_failure;
         // Decode character
        ch=decode_byte_from_lsb(arr);

         // Write decoded character to output file
        if(fwrite(&ch,1,1,decInfo->fptr_secret)!=1)
            return e_failure;
    }
    return e_success;
    
}

/* Main decoding workflow */
Status do_decoding(DecodeInfo *decInfo)
{
    // Open stego image
    if(open_files_decode(decInfo)==e_failure)
    {
        printf("Opening file unsuccessful\n");
        return e_failure;
    }
    printf("files Opened\n");
    
    // Skip BMP header (first 54 bytes)
    fseek(decInfo->fptr_stego_image,54,SEEK_SET);

    // Step 1: Decode magic string
    if(decode_magic_string(MAGIC_STRING,decInfo)==e_failure)
    {
        printf("Error....!! Decoding magic string\n");
        return e_failure;
    }
    printf("Decoded magic string\n");

    // Step 2: Decode extension size
    if(decode_secret_file_extension_size(decInfo)==e_failure)
    {
        printf("Error....!! Decoding secret file extn size\n");
        return e_failure;
    }
    printf("Decoded the secret file ext size \n");

    if(decode_secret_file_extn(decInfo)==e_failure)
    {
        printf("Error in decoding secret file extn \n");
        return e_failure;
    }
    printf("Decoding of secret file ext completed\n");

    // Open output file in write mode
    if((decInfo->fptr_secret=fopen(decInfo->secret_file_name,"wb"))==NULL)
    {
        printf("Error...!! Opening file in write mode\n");
        return e_failure;
    }
    printf("Opening %s successful\n",decInfo->secret_file_name);

    // Step 4: Decode data size
    if(decode_data_size(decInfo)==e_failure)
    {
        printf("Error....!!Decoding data size\n");
        return e_failure;
    }
    printf("Decoded the data size\n");

      // Step 5: Decode actual secret data
    if(decode_string_from_lsb(decInfo)==e_failure)
    {
        printf("Error....!!Decoding data string \n");
        return e_failure;
    }
    printf("Decoding of data string completed\n");
    return e_success;

}