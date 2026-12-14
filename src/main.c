#include "server.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "serve.h"
#define IP_ADDRESS "127.0.0.1"
#define PORT 3000

char static_directory[100];

Response* handle(Request* request) {
    // Sending a message back to the client
    Response* response = malloc(sizeof(Response));

    // Status line
    char* version = "HTTP/1.1"; 

    // Parsing file contents
    Content content = { NULL, NULL };
    char* uri = request->request_target;
    char path[100];
    snprintf(path, sizeof(path), "%s%s", static_directory, uri);
    read_file(path, static_directory, &content);

    // Return 404 if content is NULL
    if (content.content == NULL || content.mime_type == NULL) {
        // Response headers
        Headers* headers = malloc(sizeof(Headers));
        headers_init(headers, 3);
        headers_add(headers, (Header){"Server", "Custom"});
        headers_add(headers, (Header){"Content-Type", "application/json"});

        response_init(
            response,
            version,
            404,
            "Not Found",
            headers,
            "{ \"message\": \"Not found\" }" 
        );
        return response;
    }

    char* body = content.content;
    char* mime_type = content.mime_type;

    // Response headers
    Headers* headers = malloc(sizeof(Headers));
    headers_init(headers, 3);
    headers_add(headers, (Header){"Server", "Custom"});
    headers_add(headers, (Header){"Content-Type", mime_type});

    // Converting response struct into string
    response_init(
        response,
        version,
        200,
        "OK",
        headers,
        body
    );

    // Content body was allocated to the heap
    free(body);
    return response;
} 

int main(int argc, char *argv[]) {
    // Setting static directory to first argument (otherwise set to static)
    char* arg = argc > 1 ? argv[1] : "static";
    strncpy(static_directory, arg, sizeof(static_directory));

    Server server = {
        PORT,
        IP_ADDRESS,
        1024,
        *handle,
    };

    if (server_listen(&server) == EXIT_FAILURE)
        return EXIT_FAILURE;

    return EXIT_SUCCESS;
}