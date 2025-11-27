#ifndef STUDENT_H
#define STUDENT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100
#define MAX_COURSE_LEN 50
#define MAX_SUBJECTS 10
#define FILENAME "students.dat"
#define MAX_GRADE 100
#define MIN_GRADE 0

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int age;
    char course[MAX_COURSE_LEN];
    float grades[MAX_SUBJECTS];
    int num_subjects;
    float gpa;
} Student;

extern Student *students;
extern int num_students;
extern int capacity;

void initialize_system(void);
void cleanup_system(void);
void expand_capacity(void);

int add_student(void);
void display_student(const Student *s);
void display_all_students(void);
int find_student_by_id(int id);
int find_student_by_name(const char *name);
void update_student(void);
void delete_student(void);
void calculate_gpa(Student *s);

int validate_id(int id);
int validate_age(int age);
int validate_grade(float grade);

void save_to_file(void);
void load_from_file(void);

void linear_search_by_id(void);
void linear_search_by_name(void);
void binary_search_by_id(void);

void bubble_sort_by_id(void);
void bubble_sort_by_name(void);
void bubble_sort_by_gpa(void);
void insertion_sort_by_id(void);
void insertion_sort_by_name(void);
void insertion_sort_by_gpa(void);
void sort_students(void);

void compute_class_average(void);
void compute_median_gpa(void);
void find_highest_lowest_gpa(void);

void top_n_students(void);
void top_student_per_course(void);
void course_wise_average(void);

void display_menu(void);
int get_choice(void);
void search_menu(void);
void statistics_menu(void);
void reports_menu(void);
void clear_input_buffer(void);

#endif

