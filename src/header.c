#include <header.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void headers_init(Headers* headers, size_t initial_capacity) {
    headers->data = malloc(initial_capacity * sizeof(Header));
    headers->size = 0;  
    headers->capacity = initial_capacity;
} 

void headers_add(Headers* headers, Header header) {
    if (headers->size >= headers->capacity) {
        headers->capacity *= 2;
        headers->data = realloc(headers->data, headers->capacity * sizeof(Header));
    }

    // Duplicating header value 
    Header clone = { header.key, strdup(header.value) };  
    headers->data[headers->size++] = clone;
} 

Header* headers_get(Headers* headers, char* name) {
    for (int i = 0; i < headers->size; ++i) {
        Header* header = &headers->data[i];
        if (strcmp(header->key, name) == 0) 
            return header; 
    }
    return NULL;
}

void headers_free(Headers* headers) {
    if (headers == NULL)
        return;
    for (int i = 0; i < headers->size; ++i) {
        Header* header = &headers->data[i]; 
        free(header->value);
    }
    headers->data = NULL;
    free(headers->data);

    headers->size = 0;
    headers->capacity = 0;
    free(headers);
}
