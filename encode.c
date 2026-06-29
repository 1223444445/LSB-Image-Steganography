#include <stdio.h>
#include "encode.h"
#include "types.h"
#include"common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    char *bmp_ptr=strstr(argv[2],".bmp");  //check if source file has .bmp extension
    char *txt_ptr=strstr(argv[3],".");    // find extension for secret file
    if (bmp_ptr != NULL && strcmp(bmp_ptr, ".bmp") == 0)
    {
        encInfo->src_image_fname=argv[2];   // store source file name
       if (txt_ptr != NULL && (strcmp(txt_ptr, ".txt") == 0 || strcmp(txt_ptr, ".sh") == 0 || strcmp(txt_ptr, ".c") == 0))
       
        {
            encInfo->secret_fname=argv[3];  //store secret file name
            if(argv[4]==NULL)
            {
                encInfo->stego_image_fname="default.bmp";
                return e_success;
        
            }
            else
            {
                char *def_ptr=strstr(argv[4],".bmp");  //check if output is .bmp
                if(def_ptr != NULL && strcmp(def_ptr, ".bmp") == 0)
                { 
                    encInfo->stego_image_fname=argv[4];
                    return e_success;
                        
                }
                else
                {
                    printf("Error,Destination file is not in .bmp format\n");
                    return e_failure;
                }
            }
        }
        else
        {
            printf("Error ,Source file is not in .txt format\n");
            return e_failure;
        }
    }
    else
    {
        printf("Error ,Source file is not in .bmp format\n");
        return e_failure;
    }

}
Status check_capacity(EncodeInfo *encInfo)
{
  encInfo->image_capacity=get_image_size_for_bmp(encInfo->fptr_src_image);
  encInfo->size_secret_file=get_file_size(encInfo->fptr_secret);
  // check if image has enough capacity to hide magic string,extension,size and secret data
  if(encInfo->image_capacity>16+32+32+32+(8*encInfo->size_secret_file)+54)
  {
     return e_success;
  }
  else
  {
    return e_failure;
  }

}
Status do_encoding(EncodeInfo *encInfo)
{
   if(open_files(encInfo)==e_success)
   {
    printf("File opened succesfully\n");
   }
   else
   {
    return e_failure;
   }
   if(check_capacity(encInfo)==e_success)
   {
    printf("Storage capacity checked\n");
   }
   else
   {
    return e_failure;
   }
  
   if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
   {
    printf("Header copied succesfully\n");
   }
   else
   {
    return e_failure;
   }
  
   if(encode_magic_string(MAGIC_STRING,encInfo)==e_success)
   {
    printf("Magic String encoded succesfully\n");
   }
   else
   {
    return e_failure;
   }
   char *extn=strstr(encInfo->secret_fname,".");
   strcpy(encInfo->extn_secret_file,extn);
   if(encode_secret_file_extn_size(strlen(encInfo->extn_secret_file),encInfo)==e_success)
   {
    printf("Encoded the secret file extension size succesfully\n");
   }
   else
   {
    return e_failure;
   }

   if(encode_secret_file_extn(encInfo->extn_secret_file,encInfo)==e_success)
   {
    printf("Encoded the secret file extension succesfully\n");
   }
   else
   {
    return e_failure;
   }
  
   if(encode_secret_file_size(encInfo->size_secret_file,encInfo)==e_success)
   {
    printf("Encoded the secret file size succesfully\n");
   }
   else
   {
    return e_failure;
   }
 
   if(encode_secret_file_data(encInfo)==e_success)
   {
    printf("Encoded the secret file data succesfully\n");
   }
   else
   {
    return e_failure;
   }
   if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
   {
    printf("Copied the remaining data succesfully\n");
    return e_success;
   }
   else
   {
    return e_failure;
   }
   
}
uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    uint size = ftell(fptr);
    rewind(fptr);
    return size;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char temp[54];
    rewind(fptr_src_image);
    fread(temp,sizeof(char),54,fptr_src_image);  //read 54 bytes from source bmp
    fwrite(temp,sizeof(char),54,fptr_dest_image);  //write the same 54 bytes into destination bmp
    if(ftell(fptr_src_image)==ftell(fptr_dest_image))  //check if both files are at the same position
    {
        return e_success;

    }
    else
    {
        return e_failure;
    }

}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    char imag_buf[8];   //to store 8 bytes from the image
    int len=strlen(magic_string);  //find length of the magic string  
    for(int i=0;i<len;i++)
    {
        fread(imag_buf,sizeof(char),8,encInfo->fptr_src_image);  //read 8 bytes from source image
        encode_byte_to_lsb(magic_string[i],imag_buf);  //to hide one character bit by bit in lsb's
        fwrite(imag_buf,sizeof(char),8,encInfo->fptr_stego_image);
    }
        if(ftell(encInfo->fptr_src_image)==ftell(encInfo->fptr_stego_image))
        {
            return e_success;
        }
        else
        {
            return e_failure;
        }

}
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i=7;i>=0;i--)
    {
        image_buffer[7-i]=(image_buffer[7-i]&(~1)) | ((data>>i)&1); //clear lsb bit of each image byte and set it into its corresponding bit
    }
    return e_success;
    
}
Status encode_int_to_lsb(int size,char * image_buffer)
{
     for(int i=31;i>=0;i--)
    {
        image_buffer[31-i]=(image_buffer[31-i]&(~1)) | ((size>>i)&1);  // clear the lsb of each image byte
    }
    return e_success;
}
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)  // encoding the size of secret file extension
{
    char sec_buf[32];
    fread(sec_buf,sizeof(char),32,encInfo->fptr_src_image);
    encode_int_to_lsb(size,sec_buf);
    fwrite(sec_buf,sizeof(char),32,encInfo->fptr_stego_image);
    if(ftell(encInfo->fptr_src_image)==ftell(encInfo->fptr_stego_image))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)  //encoding the secret file extension
{
    char imag_buf[8];
    int len=strlen(file_extn);
    for(int i=0;i<len;i++)
    {
        fread(imag_buf,sizeof(char),8,encInfo->fptr_src_image);
        encode_byte_to_lsb(file_extn[i],imag_buf);
        fwrite(imag_buf,sizeof(char),8,encInfo->fptr_stego_image);
    }
        if(ftell(encInfo->fptr_src_image)==ftell(encInfo->fptr_stego_image))
        {
            return e_success;
        }
        else
        {
            return e_failure;
        }
}
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)  // encoding the size of secret file
{
    char sec_buf[32];
    fread(sec_buf,sizeof(char),32,encInfo->fptr_src_image);
    encode_int_to_lsb(file_size,sec_buf);
    fwrite(sec_buf,sizeof(char),32,encInfo->fptr_stego_image);
    if(ftell(encInfo->fptr_src_image)==ftell(encInfo->fptr_stego_image))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
Status encode_secret_file_data(EncodeInfo *encInfo)  //encoding the data inside the secret file
{
    rewind(encInfo->fptr_secret);
    char sec_data[encInfo->size_secret_file];
    char img_buf[8];
    fread(sec_data,sizeof(char),encInfo->size_secret_file*8,encInfo->fptr_secret);
    for(int i=0;i<encInfo->size_secret_file;i++)
    {
        
        fread(img_buf,sizeof(char),8,encInfo->fptr_src_image);
        encode_byte_to_lsb(sec_data[i],img_buf);
        fwrite(img_buf,sizeof(char),8,encInfo->fptr_stego_image);

    }
    if(ftell(encInfo->fptr_src_image)==ftell(encInfo->fptr_stego_image))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest) // encoding the remaining data from the image
{
    char temp[1];
    while( fread(temp,sizeof(char),1,fptr_src)==1)
    {
        fwrite(temp,sizeof(char),1,fptr_dest);
    }
    return e_success;
}   

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}
