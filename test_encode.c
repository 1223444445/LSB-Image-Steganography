#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
OperationType check_operation_type(char * argv[]);
EncodeInfo encInfo;
DecodeInfo dncInfo;

int main(int argc, char *argv[])
{
    if(argc<2)
    {
      printf("Insufficient number of arguments.\n");
      printf("For Encoding: ./a.out -e source_image.bmp secret.txt output_image.bmp\n");
      printf("For Decoding: ./a.out -d output_image.bmp output_file\n");
      return e_failure;
    }

    if(check_operation_type(argv)==e_encode)
    {
        if(argc>=4)
        {
            if(read_and_validate_encode_args(argv,&encInfo)==e_success)
            {
               if(do_encoding(&encInfo)==e_success)
               {
                  printf("Encoding process completed successfully.\n");
               }
               else
               {
                  printf("Encoding process failed.\n");
                  return e_failure;
               }
            }
            else
            {
               return e_failure;
            }
        }
        else
        {
            printf("Insufficient arguments for encoding.\n");
            printf("For Encoding:./a.out -e source_image.bmp secret.txt(.c or .sh) output_image.bmp\n");
            return e_failure;
        }
    }
    else if(check_operation_type(argv)==e_decode)
    {
        if(argc >= 3)
        {
            if (read_and_validate_decode_args(argv,&dncInfo)==d_success)
            {
               if(do_decoding(&dncInfo)==d_success)
               {
                  printf("Decoding process completed successfully.\n");
                  return d_success;
               }
               else
               {
                  printf("Decoding process failed.\n");
                  return d_failure;
               }
            }
            else
            {
               return d_failure;
            }
        }
        else
        {
            printf("Insufficient arguments for decoding.\n");
            printf("For Decoding:\033[0m ./a.out -d output_image.bmp output_file\n");
            return d_failure;
        }
    }
    else
    {
        printf("Unsupported operation type,Use -e for encode or -d for decode.\n");
        return d_failure;
    }
}


OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e")==0)
    {
        return e_encode;
    }
    else if(strcmp(argv[1],"-d")==0)
    {
        return e_decode;
    }
    else
    {
       return e_unsupported;
    }
}