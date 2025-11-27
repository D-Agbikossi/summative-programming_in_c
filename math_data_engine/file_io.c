#include "math_engine.h"
int load_from_file(const char *filename) {
    if (filename == NULL || strlen(filename) == 0) {
        print_error("Invalid filename");
        return 0;
    }
    
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        print_error("Cannot open file for reading");
        return 0;
    }
    
    clear_dataset(&dataset);
    
    double value;
    int count = 0;
    char line[256];
    
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Ignore empty lines or comments in the input file
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') {
            continue;
        }
        
        if (sscanf(line, "%lf", &value) == 1) {
            if (!add_element(&dataset, value)) {
                print_error("Failed to add element from file");
                fclose(fp);
                return 0;
            }
            count++;
        }
    }
    
    fclose(fp);
    
    if (count > 0) {
        char msg[256];
        snprintf(msg, sizeof(msg), "Loaded %d values from %s", count, filename);
        print_success(msg);
        return 1;
    } else {
        print_error("No valid data found in file");
        return 0;
    }
}

int save_to_file(const char *filename) {
    if (filename == NULL || strlen(filename) == 0) {
        print_error("Invalid filename");
        return 0;
    }
    
    if (is_empty(&dataset)) {
        print_error("Dataset is empty. Nothing to save.");
        return 0;
    }
    
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        print_error("Cannot open file for writing");
        return 0;
    }
    
    fprintf(fp, "# Dataset exported from Math and Data Processing Engine\n");
    fprintf(fp, "# Size: %d\n", dataset.size);
    fprintf(fp, "# Format: one value per line\n\n");
    
    for (int i = 0; i < dataset.size; i++) {
        // Persist each value on its own line for easy parsing
        fprintf(fp, "%.6f\n", dataset.data[i]);
    }
    
    fclose(fp);
    
    char msg[256];
    snprintf(msg, sizeof(msg), "Saved %d values to %s", dataset.size, filename);
    print_success(msg);
    return 1;
}

void display_file_menu(void) {
    printf("\n=== File Operations ===\n");
    printf("1. Load data from file\n");
    printf("2. Save data to file\n");
    printf("3. Back to main menu\n");
    printf("Enter choice: ");
}

