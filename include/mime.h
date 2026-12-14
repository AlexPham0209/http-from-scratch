typedef struct MimeEntry {
  char *extension;
  char *mime_type;
} MimeEntry;

static const MimeEntry types[] = {{"html", "text/html"},
                                  {"css", "text/css"},
                                  {"js", "application/javascript"},
                                  {"png", "image/png"},
                                  {"jpg", "image/jpeg"},
                                  {"jpeg", "image/jpeg"}};

char *get_mime_type(const char *path);