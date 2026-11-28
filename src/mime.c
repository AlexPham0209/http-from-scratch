#include "mime.h"
#include <string.h>
#include <strings.h>

char* get_mime_type(const char* extension) {
    if (extension == NULL)
        return "application/octet-stream";

    int length = sizeof(types) / sizeof(types[0]); 
    for (int i = 0; i < length; ++i) {
        MimeEntry entry = types[i];
        if (strcasecmp(extension, entry.extension) == 0)
            return entry.mime_type;
    }
    return "application/octet-stream";
}