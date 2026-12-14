#include <complex.h>
#include <linux/limits.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "serve.h"
#include "mime.h"

// Validating path to prevent path traversal attacks and other exploits
int is_valid_path(char *path, char* start_path) {
    if (path == NULL || start_path == NULL)
        return 0;

    // Getting the absolute path
    char buf[PATH_MAX + 1];
    char start_buf[PATH_MAX + 1];
    char* real_path = realpath(path, buf);
    char* start_real_path = realpath(start_path, start_buf);

    // Invalid path parsing
    if (start_real_path == NULL || real_path == NULL)
        return 0;

    // Absolute paths are not allowed        
    if (strcmp(path, real_path) == 0) 
        return 0;
    
    // Paths that are not regular files are not allowed
    struct stat s;
    if(stat(path,&s) == 0 && !(s.st_mode & S_IFREG)) 
        return 0;
    
    // If the start of the real path is the same as the real path of the starting directory, then it is valid 
    return strncmp(start_real_path, real_path, strlen(start_real_path)) == 0;
}

char* get_filename_ext(const char *filename) {
    char *dot = strrchr(filename, '.');
    if(!dot || dot == filename) return "";
    return dot + 1;
}

void read_file(char* path, char* start_path, Content* content) {
    // Ensure that the file is in the start/static directory
    if (!is_valid_path(path, start_path))
        return;

    FILE* file = fopen(path, "rb");
    if (file == NULL) {
        perror("Unable to open file.");
        return;
    }

    // Getting file extension to get MIME type
    char* extension = get_filename_ext(path);
    char* mime_type = get_mime_type(extension);
    // Reading contents from file character by character
    int CUR_MAX = 1024;
    char* buffer = malloc(sizeof(char) * CUR_MAX);
    int length = 0;

    char ch;
    while ((ch = fgetc(file)) != EOF) {
        if (length == CUR_MAX) { 
            CUR_MAX *= 2; 
            buffer = realloc(buffer, CUR_MAX); 
        } 
        buffer[length++] = ch; 
    }

    content->content = buffer;
    content->mime_type = mime_type;
    fclose(file);
}

void content_free(Content* content) {
    if (content == NULL)
        return;

    if (content->content != NULL)
        free(content->content);

    content->mime_type = NULL;
    free(content);
}