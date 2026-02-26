// base functions for main.c

#include <stdio.h>
#include <time.h>
#include <string.h>


char* get_datetime(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    
    strftime(buffer, size, "%d.%m.%Y | %H:%M", t);
    return buffer;
}
