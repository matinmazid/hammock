#include "fileHandler.h"
#include "util.h"
#include <jansson.h>
#include <string.h>
#include <openssl/evp.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>



char* encodeForBase64(char *inputChar);
char* decodeForBase64(char *inputChar);

struct requestResults readFile(char* );

struct requestResults loadFile(char* fileName)
{
    struct stat info;
    struct requestResults rtn={0};
    if (stat(fileName,&info)==0)
    {
        if (!(S_ISDIR(info.st_mode)|| (S_ISREG(info.st_mode))))
        {
            log_error("%s not a readable file or link ",fileName);
            return rtn;
        }

        rtn=readFile(fileName);
        
    }
    else if (errno==ENOENT) // no file create a empty one
    {
        log_info("no such file ");
        
    }
   return rtn; 
}

struct requestResults readFile(char * filePath)
{
    log_info("reading %s", filePath);
    json_error_t jsonError;
    json_t* jsonObjectPtr;
    jsonObjectPtr=   json_load_file(filePath, JSON_DECODE_ANY|JSON_ALLOW_NUL,&jsonError);

    struct requestResults rtn={0};
    const char * methodValue=json_string_value(json_object_get(jsonObjectPtr,"method"));
    const char* urlValue=json_string_value(json_object_get(jsonObjectPtr,"url"));
    const char* responseBodyValue=json_string_value(json_object_get(jsonObjectPtr,"response"));
    const char* requestValue=json_string_value(json_object_get(jsonObjectPtr,"request"));

    rtn.url=strdup(urlValue);
    rtn.method=strdup(methodValue);
    rtn.response=strdup(responseBodyValue);
    rtn.request=strdup(requestValue);

    json_decref(jsonObjectPtr);
    return rtn;
}

char* decodeForBase64(char* inputChar){
    return NULL;
}
char * encodeForBase64(char* inputChar)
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
    char* encodedResponse=encodeForBase64(response);
    char* encodedRequest=encodeForBase64(request);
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