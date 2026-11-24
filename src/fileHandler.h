#ifndef __HAMMOCK_FILE_HANDLER_H
#define __HAMMOCK_FILE_HANDLER_H
#include <jansson.h>
#include <stdbool.h>
#include "util.h"
extern bool saveFile (char *request, char *response,char * method, char* url,char *filePath) ;
#endif