#include <stdio.h>
#include<string.h>
#include<stdlib.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

OperationType check_operation_type(char *argv[])
{


    if(strcmp(argv[1],"-e")==0) 
    {    
        return e_encode;
    }
    else if(strcmp(argv[1],"-d")==0)
        return e_decode;
    else
        return e_unsupported;
    
}

int main(int argc, char *argv[])
{
    // Check if user has passed minimum arguments
    if(argc<3)
    {
        printf("No sufficient input\n");
        printf("for encoding --> ./a.out -e beautiful.bmp secret.txt [optional new name]\n");
        printf("for decoding --> ./a.out -d stego.bmp secret.txt [optional new name]\n");
        exit(3);
        
    }
    //res = check_operationType(argv);
    int ret=check_operation_type(argv);
   
    if(ret==e_encode)        //res -> e_encode -> read_and_validate_encodde_arg(); -> do_encoding();
    {
        if(argc<4)
        {
            printf("Insufficient inputs\n");
            return 0;
        }
        printf("encoding part:\n");
        EncodeInfo encInfo;
        int ret = read_and_validate_encode_args(argv, &encInfo);
        if(ret==e_success)
        {
            printf("data entered into structure\n");
             // Call encoding function
            if(do_encoding(&encInfo)==e_failure)
                return 0;
        }
        else if(ret==e_failure)
        {
            printf("data entry failed\n");
            return 0;
        }

        
    }
    
    else if(ret == e_decode)        //res -> e_decode -> read_and_validate_decode_arg();  -> do_decoding();
    {
        printf("decoding part:\n");
        DecodeInfo decInfo;
        int ret = read_and_validate_decode_args(argv,&decInfo);
        if(ret == e_success)
        {
            printf("data entered into structure\n");
             // Call decoding function
            if(do_decoding(&decInfo)==e_failure)
                return 0;
        }
        else if(ret == e_failure)
        {
            printf("data entry failed\n");
            return 0;
        }
    }


    else if(ret ==e_unsupported)     //res -> e_usupported -> error -> terminate
    {
        printf("invalid input\n");
        return 0;
    }

    return 0;
}