#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBJECTS 6
#define MAX_NAME 50
#define MAX_STUDENTS 100

typedef struct {
    int roll_number;
    char name[MAX_NAME];
    int marks[MAX_SUBJECTS];
    int num_subjects;
    float average;
    char grade;
    int passed;
} Student;

// Function declarations
void compute_result(Student *s);
void display_student(const Student *s);
int add_student(Student *arr, int *n, int max_students);
void display_all(const Student *arr, int n);
Student* search_by_roll(Student *arr, int n, int roll);
void sort_by_average(Student *arr, int n);
void display_rank_list(Student *arr, int n);
Student* topper(Student *arr, int n);
void compute_stats(Student *arr, int n);
void display_failures(Student *arr, int n);
void save_to_file(const Student *arr, int n, const char *filename);
void load_from_file(Student *arr, int *n, const char *filename);

int main() {
    Student *students = malloc(MAX_STUDENTS * sizeof(Student));
    if (students == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    int count = 0;
    const char *filename = "results.dat";

    // Load existing records from file on startup
    load_from_file(students, &count, filename);

    int choice;
    do {
        printf("\n===== ResultPro =====\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search by Roll Number\n");
        printf("4. Rank List\n");
        printf("5. Statistics & Failures\n");
        printf("6. Save Records\n");
        printf("7. Exit\n");
        printf("=====================\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n'); // clear buffer
            continue;
        }

        switch (choice) {
            case 1:
                add_student(students, &count, MAX_STUDENTS);
                break;
            case 2:
                display_all(students, count);
                break;
            case 3: {
                int roll;
                printf("Enter roll number to search: ");
                scanf("%d", &roll);
                Student *found = search_by_roll(students, count, roll);
                if (found != NULL) {
                    display_student(found);
                } else {
                    printf("Student with roll number %d not found.\n", roll);
                }
                break;
            }
            case 4:
                display_rank_list(students, count);
                break;
            case 5:
                compute_stats(students, count);
                display_failures(students, count);
                break;
            case 6:
                save_to_file(students, count, filename);
                break;
            case 7:
                save_to_file(students, count, filename);
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 7);

    free(students);
    return 0;
}

void compute_result(Student *s) {
    int total = 0;
    s->passed = 1;
    for (int i = 0; i < s->num_subjects; i++) {
        total += s->marks[i];
        if (s->marks[i] < 35) {
            s->passed = 0;
        }
    }
    // Fixed Bug 1: Cast total to float before division to preserve decimal precision
    s->average = (s->num_subjects > 0) ? ((float)total / s->num_subjects) : 0.0f;

    if (s->average >= 90) s->grade = 'A';
    else if (s->average >= 75) s->grade = 'B';
    else if (s->average >= 60) s->grade = 'C';
    else if (s->average >= 50) s->grade = 'D';
    else s->grade = 'F';
}

void display_student(const Student *s) {
    int total = 0;
    for (int i = 0; i < s->num_subjects; i++) {
        total += s->marks[i];
    }
    
    printf("\n============================================\n");
    printf("                  RESULT CARD               \n");
    printf("============================================\n");
    printf("Roll No   : %d\n", s->roll_number);
    printf("Name      : %s\n", s->name);
    printf("--------------------------------------------\n");
    for (int i = 0; i < s->num_subjects; i++) {
        printf("Subject %d : %d\n", i + 1, s->marks[i]);
    }
    printf("--------------------------------------------\n");
    printf("Total     : %d / %d\n", total, s->num_subjects * 100);
    printf("Average   : %.2f\n", s->average);
    printf("Grade     : %c\n", s->grade);
    printf("Result    : %s\n", s->passed ? "PASS" : "FAIL");
    printf("============================================\n");
}

int add_student(Student *arr, int *n, int max_students) {
    if (*n >= max_students) {
        printf("Student list is full. Cannot add more records.\n");
        return 0;
    }

    Student new_s;
    
    // Roll number validation
    while (1) {
        printf("Enter roll number (positive integer): ");
        if (scanf("%d", &new_s.roll_number) == 1 && new_s.roll_number > 0) {
            // Check for duplicate roll number
            int duplicate = 0;
            for (int i = 0; i < *n; i++) {
                if (arr[i].roll_number == new_s.roll_number) {
                    duplicate = 1;
                    break;
                }
            }
            if (duplicate) {
                printf("Error: Roll number already exists. Enter a unique roll number.\n");
            } else {
                break;
            }
        } else {
            printf("Invalid input. Please enter a positive integer.\n");
            while (getchar() != '\n');
        }
    }

    // Name validation
    while (1) {
        printf("Enter student name: ");
        getchar(); // consume leftover newline
        fgets(new_s.name, MAX_NAME, stdin);
        new_s.name[strcspn(new_s.name, "\n")] = 0; // remove trailing newline
        if (strlen(new_s.name) > 0) {
            break;
        }
        printf("Name cannot be empty.\n");
    }

    // Number of subjects validation
    while (1) {
        printf("Enter number of subjects (1 to %d): ", MAX_SUBJECTS);
        if (scanf("%d", &new_s.num_subjects) == 1 && new_s.num_subjects > 0 && new_s.num_subjects <= MAX_SUBJECTS) {
            break;
        }
        printf("Invalid number of subjects. Must be between 1 and %d.\n", MAX_SUBJECTS);
        while (getchar() != '\n');
    }

    // Marks validation
    for (int i = 0; i < new_s.num_subjects; i++) {
        while (1) {
            printf("Enter marks for Subject %d (0-100): ", i + 1);
            if (scanf("%d", &new_s.marks[i]) == 1 && new_s.marks[i] >= 0 && new_s.marks[i] <= 100) {
                break;
            }
            printf("Invalid marks. Must be between 0 and 100.\n");
            while (getchar() != '\n');
        }
    }

    compute_result(&new_s);
    arr[*n] = new_s;
    (*n)++;
    printf("Student added successfully!\n");
    return 1;
}

void display_all(const Student *arr, int n) {
    if (n == 0) {
        printf("No student records available.\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        display_student(&arr[i]);
    }
}

Student* search_by_roll(Student *arr, int n, int roll) {
    for (int i = 0; i < n; i++) {
        // Fixed Bug 2: Used '==' instead of '=' for comparison
        if (arr[i].roll_number == roll) {
            return &arr[i];
        }
    }
    return NULL;
}

void sort_by_average(Student *arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].average < arr[j + 1].average) {
                Student temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void display_rank_list(Student *arr, int n) {
    if (n == 0) {
        printf("No student records available.\n");
        return;
    }

    // Create a temporary copy to sort without permanently changing global insertion order if desired
    Student *temp_arr = malloc(n * sizeof(Student));
    for (int i = 0; i < n; i++) temp_arr[i] = arr[i];
    
    sort_by_average(temp_arr, n);

    printf("\n===== RANK LIST =====\n");
    printf("%-6s %-8s %-20s %-8s %-6s\n", "Rank", "Roll", "Name", "Avg", "Grade");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-6d %-8d %-20s %-8.2f %-6c\n", i + 1, temp_arr[i].roll_number, temp_arr[i].name, temp_arr[i].average, temp_arr[i].grade);
    }
    printf("--------------------------------------------------\n");
    free(temp_arr);
}

Student* topper(Student *arr, int n) {
    if (n == 0) return NULL;
    Student *top = &arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i].average > top->average) {
            top = &arr[i];
        }
    }
    return top;
}

void compute_stats(Student *arr, int n) {
    if (n == 0) {
        printf("No records to compute statistics.\n");
        return;
    }

    int passed_count = 0;
    float total_class_avg = 0;
    float highest = arr[0].average;
    float lowest = arr[0].average;

    for (int i = 0; i < n; i++) {
        if (arr[i].passed) passed_count++;
        total_class_avg += arr[i].average;
        if (arr[i].average > highest) highest = arr[i].average;
        if (arr[i].average < lowest) lowest = arr[i].average;
    }

    int failed_count = n - passed_count;
    // Fixed integer division issue using explicit float cast
    float pass_percentage = ((float)passed_count / n) * 100.0f;
    float class_average = total_class_avg / n;

    printf("\n===== CLASS STATISTICS =====\n");
    printf("Total Students    : %d\n", n);
    printf("Passed            : %d\n", passed_count);
    printf("Failed            : %d\n", failed_count);
    printf("Pass Percentage   : %.2f%%\n", pass_percentage);
    printf("Class Average     : %.2f\n", class_average);
    printf("Highest Average   : %.2f\n", highest);
    printf("Lowest Average    : %.2f\n", lowest);
    printf("============================\n");
}

void display_failures(Student *arr, int n) {
    printf("\n===== FAILURE REPORT =====\n");
    int failure_found = 0;
    for (int i = 0; i < n; i++) {
        if (!arr[i].passed) {
            failure_found = 1;
            printf("Roll No: %d | Name: %s failed in subjects: ", arr[i].roll_number, arr[i].name);
            for (int j = 0; j < arr[i].num_subjects; j++) {
                if (arr[i].marks[j] < 35) {
                    printf("Sub %d (%d) ", j + 1, arr[i].marks[j]);
                }
            }
            printf("\n");
        }
    }
    if (!failure_found) {
        printf("No students have failed!\n");
    }
    printf("==========================\n");
}

void save_to_file(const Student *arr, int n, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: Could not open file for writing.\n");
        return;
    }
    fwrite(&n, sizeof(int), 1, fp);
    fwrite(arr, sizeof(Student), n, fp);
    fclose(fp);
    printf("Records successfully saved to %s.\n", filename);
}

void load_from_file(Student *arr, int *n, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        // Fixed Bug 3: Handle case where file doesn't exist on first run gracefully
        printf("No existing save file found. Starting with an empty record list.\n");
        *n = 0;
        return;
    }
    if (fread(n, sizeof(int), 1, fp) != 1) {
        *n = 0;
    } else {
        fread(arr, sizeof(Student), *n, fp);
        printf("Loaded %d student records from %s.\n", *n, filename);
    }
    fclose(fp);
}