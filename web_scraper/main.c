#include "web_scraper.h"
ThreadData thread_data[MAX_URLS];
int num_urls = 0;
pthread_t threads[MAX_URLS];

int main(int argc, char *argv[]) {
    printf("========================================\n");
    printf("  MULTI-THREADED WEB SCRAPER\n");
    printf("========================================\n\n");
    
    const char *urls[MAX_URLS];
    int url_count = 0;
    
    if (argc > 1) {
        for (int i = 1; i < argc && url_count < MAX_URLS; i++) {
            if (validate_url(argv[i])) {
                urls[url_count++] = argv[i];
            } else {
                printf("Warning: Invalid URL skipped: %s\n", argv[i]);
            }
        }
    } else {
        printf("Enter URLs to scrape (one per line, empty line to finish):\n");
        printf("Example: http://example.com\n\n");
        
        char input[MAX_URL_LEN];
        while (url_count < MAX_URLS) {
            printf("URL %d: ", url_count + 1);
            
            if (fgets(input, MAX_URL_LEN, stdin) == NULL) {
                break;
            }
            
            input[strcspn(input, "\n")] = '\0';
            
            if (strlen(input) == 0) {
                break;
            }
            
            if (validate_url(input)) {
                char *url_copy = (char *)malloc(strlen(input) + 1);
                if (url_copy != NULL) {
                    // Keep a dedicated copy because input buffer will be reused
                    strcpy(url_copy, input);
                    urls[url_count++] = url_copy;
                } else {
                    print_error("Memory allocation failed");
                }
            } else {
                printf("Invalid URL format. Please use http:// or https://\n");
            }
        }
    }
    
    if (url_count == 0) {
        print_error("No valid URLs provided. Exiting.");
        return 1;
    }
    
    printf("\nStarting download of %d URL(s) using %d thread(s)...\n\n", 
           url_count, url_count);
    
    if (create_threads(urls, url_count) != 0) {
        // Bail out if thread creation failed for any URL
        print_error("Failed to create threads");
        return 1;
    }
    
    printf("\nWaiting for all downloads to complete...\n");
    wait_for_threads(url_count);
    
    print_thread_results(url_count);
    
    if (argc == 1) {
        // Command-line arguments reuse existing strings, so only free interactive copies
        for (int i = 0; i < url_count; i++) {
            free((void *)urls[i]);
        }
    }
    
    printf("\nScraping complete!\n");
    return 0;
}

