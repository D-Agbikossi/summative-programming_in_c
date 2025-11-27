#include "web_scraper.h"
void print_error(const char *message) {
    fprintf(stderr, "ERROR: %s\n", message);
}

void print_success(const char *message) {
    printf("SUCCESS: %s\n", message);
}

void print_info(const char *message) {
    printf("INFO: %s\n", message);
}

int validate_url(const char *url) {
    if (url == NULL || strlen(url) == 0) {
        return 0;
    }
    
    if (strlen(url) < 7) {
        return 0;
    }
    
    if (strncmp(url, "http://", 7) != 0 && 
        strncmp(url, "https://", 8) != 0) {
        // Only plain HTTP/S schemes are accepted by this lightweight client
        return 0;
    }
    
    return 1;
}

int is_valid_http_url(const char *url) {
    return validate_url(url);
}

