#include "student.h"
void save_to_file(void) {
    FILE *fp = fopen(FILENAME, "wb");
    if (fp == NULL) {
        printf("ERROR: Cannot open file for writing: %s\n", FILENAME);
        return;
    }
    
    if (fwrite(&num_students, sizeof(int), 1, fp) != 1) {
        // Store the number of records first for easy deserialization
        printf("ERROR: Failed to write student count.\n");
        fclose(fp);
        return;
    }
    
    if (num_students > 0) {
        if (fwrite(students, sizeof(Student), num_students, fp) != num_students) {
            printf("ERROR: Failed to write all student records.\n");
            fclose(fp);
            return;
        }
    }
    
    fclose(fp);
    printf("Data saved to %s successfully.\n", FILENAME);
}

void load_from_file(void) {
    FILE *fp = fopen(FILENAME, "rb");
    if (fp == NULL) {
        return;
    }
    
    int count;
    if (fread(&count, sizeof(int), 1, fp) != 1) {
        printf("ERROR: Failed to read student count from file.\n");
        fclose(fp);
        return;
    }
    
    if (count <= 0) {
        fclose(fp);
        return;
    }
    
    while (capacity < count) {
        // Grow until we have enough room for everything from disk
        expand_capacity();
    }
    
    if (fread(students, sizeof(Student), count, fp) != count) {
        printf("ERROR: Failed to read all student records from file.\n");
        fclose(fp);
        return;
    }
    
    num_students = count;
    fclose(fp);
}

void initialize_system(void) {
    capacity = 10;
    students = (Student *)malloc(capacity * sizeof(Student));
    if (students == NULL) {
        printf("ERROR: Memory allocation failed!\n");
        exit(1);
    }
    load_from_file();
    printf("System initialized. Loaded %d student(s) from file.\n", num_students);
}

void cleanup_system(void) {
    save_to_file();
    if (students != NULL) {
        free(students);
        students = NULL;
    }
    printf("System cleaned up. Data saved.\n");
}

