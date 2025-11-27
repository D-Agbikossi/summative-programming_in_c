#include "web_scraper.h"
char* generate_filename(int thread_id, const char *url) {
    static char filename[MAX_FILENAME_LEN];
    
    char url_copy[MAX_URL_LEN];
    strncpy(url_copy, url, MAX_URL_LEN - 1);
    url_copy[MAX_URL_LEN - 1] = '\0';
    
    char *domain = url_copy;
    if (strncmp(domain, "http://", 7) == 0) {
        domain += 7;
    } else if (strncmp(domain, "https://", 8) == 0) {
        domain += 8;
    }
    
    char *path_start = strchr(domain, '/');
    if (path_start != NULL) {
        *path_start = '\0';
    }
    
    for (int i = 0; domain[i] != '\0'; i++) {
        if (domain[i] == '.' || domain[i] == ':' || domain[i] == '/') {
            // Replace characters that are unsafe on most filesystems
            domain[i] = '_';
        }
    }
    
    snprintf(filename, MAX_FILENAME_LEN, "thread_%d_%s.txt", thread_id, domain);
    
    return filename;
}

int save_to_file(const char *filename, const char *content, size_t content_size) {
    if (filename == NULL || content == NULL) {
        return -1;
    }
    
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return -1;
    }
    
    size_t written = fwrite(content, 1, content_size, fp);
    fclose(fp);
    
    if (written != content_size) {
        return -1;
    }
    
    return 0;
}

