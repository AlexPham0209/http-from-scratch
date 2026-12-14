typedef struct Content {
  char *path;
  char *content;
  char *mime_type;
} Content;

int is_valid_path(char *path, char *start_path);
char *get_filename_ext(const char *filename);
void read_file(char *path, char *start_path, Content *content);
void content_free(Content *content);