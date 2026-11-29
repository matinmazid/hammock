#ifndef __HAMMOCK_FILE_HANDLER_H
#define __HAMMOCK_FILE_HANDLER_H
#include <stdbool.h>

struct requestResults{
    char* request;
    char* response;
    char* method;
    char* url;
};

bool saveFile (char *request, char *response,char * method, char* url,char *filePath) ;
extern char * fileHandleErrorStr;
struct requestResults loadFile(char* fileName);

#endif