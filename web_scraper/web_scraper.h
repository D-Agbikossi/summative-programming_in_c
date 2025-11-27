#ifndef WEB_SCRAPER_H
#define WEB_SCRAPER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <errno.h>

#define MAX_URL_LEN 512
#define MAX_FILENAME_LEN 256
#define MAX_BUFFER_SIZE 65536
#define MAX_URLS 100

typedef struct {
    int thread_id;
    char url[MAX_URL_LEN];
    char filename[MAX_FILENAME_LEN];
    int success;
    char error_message[256];
} ThreadData;

extern ThreadData thread_data[MAX_URLS];
extern int num_urls;
extern pthread_t threads[MAX_URLS];

int fetch_url(const char *url, char *buffer, size_t buffer_size);
int download_webpage(const char *url, char **content, size_t *content_size);

int save_to_file(const char *filename, const char *content, size_t content_size);
char* generate_filename(int thread_id, const char *url);

void* thread_function(void *arg);
int create_threads(const char *urls[], int count);
void wait_for_threads(int count);
void print_thread_results(int count);

int validate_url(const char *url);
int is_valid_http_url(const char *url);

void print_error(const char *message);
void print_success(const char *message);
void print_info(const char *message);

#endif

