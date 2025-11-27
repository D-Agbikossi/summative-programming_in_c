#include "math_engine.h"
Dataset dataset = {NULL, 0, 0};

Dataset* create_dataset(int initial_capacity) {
    Dataset *ds = (Dataset*)malloc(sizeof(Dataset));
    if (ds == NULL) {
        print_error("Memory allocation failed for dataset structure");
        return NULL;
    }
    
    ds->capacity = (initial_capacity > 0) ? initial_capacity : 10;
    ds->size = 0;
    ds->data = (double*)malloc(ds->capacity * sizeof(double));
    
    if (ds->data == NULL) {
        print_error("Memory allocation failed for dataset data");
        free(ds);
        return NULL;
    }
    
    return ds;
}

void destroy_dataset(Dataset *ds) {
    if (ds != NULL) {
        if (ds->data != NULL) {
            free(ds->data);
            ds->data = NULL;
        }
        free(ds);
    }
}

static void expand_dataset(Dataset *ds) {
    if (ds->size >= ds->capacity) {
        int new_capacity = ds->capacity * 2;
        double *new_data = (double*)realloc(ds->data, new_capacity * sizeof(double));
        
        if (new_data == NULL) {
            print_error("Memory reallocation failed");
            return;
        }
        
        // Replace the backing buffer only after realloc succeeds
        ds->data = new_data;
        ds->capacity = new_capacity;
    }
}

int add_element(Dataset *ds, double value) {
    if (ds == NULL) {
        print_error("Invalid dataset pointer");
        return 0;
    }
    
    expand_dataset(ds);
    ds->data[ds->size] = value;
    ds->size++;
    
    return 1;
}

int insert_element(Dataset *ds, int index, double value) {
    if (ds == NULL) {
        print_error("Invalid dataset pointer");
        return 0;
    }
    
    if (!validate_index(index, ds->size + 1)) {
        print_error("Invalid index for insertion");
        return 0;
    }
    
    expand_dataset(ds);
    
    for (int i = ds->size; i > index; i--) {
        // Shift everything one slot to make room for the new value
        ds->data[i] = ds->data[i - 1];
    }
    
    ds->data[index] = value;
    ds->size++;
    
    return 1;
}

int remove_element(Dataset *ds, int index) {
    if (ds == NULL) {
        print_error("Invalid dataset pointer");
        return 0;
    }
    
    if (is_empty(ds)) {
        print_error("Dataset is empty");
        return 0;
    }
    
    if (!validate_index(index, ds->size)) {
        print_error("Invalid index for removal");
        return 0;
    }
    
    for (int i = index; i < ds->size - 1; i++) {
        // Compact the array so there is no gap after removal
        ds->data[i] = ds->data[i + 1];
    }
    
    ds->size--;
    
    return 1;
}

int modify_element(Dataset *ds, int index, double new_value) {
    if (ds == NULL) {
        print_error("Invalid dataset pointer");
        return 0;
    }
    
    if (!validate_index(index, ds->size)) {
        print_error("Invalid index for modification");
        return 0;
    }
    
    ds->data[index] = new_value;
    return 1;
}

void display_dataset(const Dataset *ds) {
    if (ds == NULL || ds->data == NULL) {
        print_error("Invalid dataset");
        return;
    }
    
    if (is_empty(ds)) {
        printf("Dataset is empty.\n");
        return;
    }
    
    printf("\n=== Dataset Contents ===\n");
    printf("Size: %d, Capacity: %d\n\n", ds->size, ds->capacity);
    
    for (int i = 0; i < ds->size; i++) {
        printf("[%d] %.2f", i, ds->data[i]);
        if ((i + 1) % 5 == 0) {
            // Every five items print a newline
            printf("\n");
        } else if (i < ds->size - 1) {
            printf("  ");
        }
    }
    printf("\n\n");
}

void clear_dataset(Dataset *ds) {
    if (ds != NULL) {
        ds->size = 0;
    }
}

bool is_empty(const Dataset *ds) {
    return (ds == NULL || ds->size == 0);
}

void initialize_dataset(void) {
    if (dataset.data == NULL) {
        dataset.capacity = 10;
        dataset.size = 0;
        dataset.data = (double*)malloc(dataset.capacity * sizeof(double));
        if (dataset.data == NULL) {
            print_error("Failed to initialize dataset");
            exit(1);
        }
    }
}

void cleanup_dataset(void) {
    if (dataset.data != NULL) {
        free(dataset.data);
        dataset.data = NULL;
        dataset.size = 0;
        dataset.capacity = 0;
    }
}

