#include "fileHandler.h"
#include "util.h"
#include <jansson.h>
#include <string.h>
#include <openssl/evp.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>



// int loadFile(char* fileName, struct requestResults* );
char* allocateForBase64(char *inputChar);

int loadFile(char* fileName, struct requestResults*  requestResult)
{
    struct stat info;
    if (stat(fileName,&info)==0)
    {
    //    readFile(fileName) ;
    }
    else if (errno==ENOENT) // no file create a empty one
    {
        return 1;
    }
   return 0; 
}

char * allocateForBase64(char* inputChar)
{
    int inputLength=strlen(inputChar);
    unsigned char * allocatedBase64=calloc(4 * ((inputLength+ 2) / 3) + 1,sizeof *inputChar);

    log_info("response >> : %s", inputChar);
    int out_len = EVP_EncodeBlock(allocatedBase64, 
        (const unsigned char*)inputChar, 
        inputLength);
    log_info("encoded %d allocated %d", out_len,4 * ((inputLength+ 2) / 3) + 1 );
    log_info("base64 : %s",allocatedBase64);
    return (char *) allocatedBase64;
}

bool saveFile (char *request, char *response, char *method, char * url, char *filePath) {
    json_auto_t *root = json_object();
    // json_error_t error;
    // log_info("response: %s", response);
    log_info("length: %d", (int) strlen(response));
    char* encodedResponse=allocateForBase64(response);
    char* encodedRequest=allocateForBase64(request);
    log_info("b54 encoded %s",encodedResponse);

    json_object_set_new(root, "request", json_string(encodedRequest));
    json_object_set_new(root, "response", json_string(encodedResponse));
    json_object_set_new(root,"method",json_string(method));
    json_object_set_new(root,"url",json_string(url));

    if (json_dump_file(root, filePath, JSON_INDENT(4)) == -1) {
        fprintf(stderr, "Error saving JSON to file: \n" );
        log_error("Error saving JSON to file: \n" );
        return false;
    }
    return true;
}