#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SUBJECTS 5
#define FILE_NAME "students.dat"

typedef struct {
    int rollNo;
    char name[50];
    float marks[MAX_SUBJECTS];
    float total;
    float percentage;
    char grade[3];
    char status[6];
} Student;

// Calculate total, percentage, grade, and pass/fail status
void calculateResult(Student *s) {
    s->total = 0.0f;
    bool failedSubject = false;

    for (int i = 0; i < MAX_SUBJECTS; i++) {
        s->total += s->marks[i];
        if (s->marks[i] < 33.0f) {
            failedSubject = true;
        }
    }

    s->percentage = (s->total / (MAX_SUBJECTS * 100.0f)) * 100.0f;

    if (failedSubject || s->percentage < 40.0f) {
        strcpy(s->grade, "F");
        strcpy(s->status, "FAIL");
    } else {
        strcpy(s->status, "PASS");
        if (s->percentage >= 90.0f) strcpy(s->grade, "A+");
        else if (s->percentage >= 80.0f) strcpy(s->grade, "A");
        else if (s->percentage >= 70.0f) strcpy(s->grade, "B");
        else if (s->percentage >= 60.0f) strcpy(s->grade, "C");
        else strcpy(s->grade, "D");
    }
}

// Check if a roll number already exists in the file
bool rollExists(int rollNo) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) return false;

    Student s;
    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.rollNo == rollNo) {
            fclose(fp);
            return true;
        }
    }
    fclose(fp);
    return false;
}

// Safely input marks for all subjects
void inputMarks(Student *s) {
    for (int i = 0; i < MAX_SUBJECTS; i++) {
        while (true) {
            printf("Enter marks for Subject %d (0-100): ", i + 1);
            if (scanf("%f", &s->marks[i]) == 1 && s->marks[i] >= 0.0f && s->marks[i] <= 100.0f) {
                break;
            }
            printf("Invalid input! Please enter marks between 0 and 100.\n");
            while (getchar() != '\n'); // clear invalid buffer
        }
    }
}

// Add a new student record
void addStudent() {
    Student s;
    printf("\nEnter Roll Number: ");
    if (scanf("%d", &s.rollNo) != 1 || s.rollNo <= 0) {
        printf("Invalid Roll Number!\n");
        while (getchar() != '\n');
        return;
    }

    if (rollExists(s.rollNo)) {
        printf("Error: Roll Number %d already exists!\n", s.rollNo);
        return;
    }

    while (getchar() != '\n'); // clear newline
    printf("Enter Student Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0';

    inputMarks(&s);
    calculateResult(&s);

    FILE *fp = fopen(FILE_NAME, "ab");
    if (!fp) {
        printf("Error: Could not open file for writing.\n");
        return;
    }
    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);

    printf("\nStudent record added successfully! (Grade: %s | Status: %s)\n", s.grade, s.status);
}

// Display all stored student records
void displayAll() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) {
        printf("\nNo student records found.\n");
        return;
    }

    Student s;
    int count = 0;
    printf("\n===========================================================================\n");
    printf("%-10s %-22s %-10s %-12s %-7s %-8s\n", "Roll No", "Name", "Total", "Percentage", "Grade", "Status");
    printf("===========================================================================\n");

    while (fread(&s, sizeof(Student), 1, fp)) {
        printf("%-10d %-22s %-10.1f %-11.2f%% %-7s %-8s\n",
               s.rollNo, s.name, s.total, s.percentage, s.grade, s.status);
        count++;
    }
    printf("===========================================================================\n");
    if (count == 0) printf("No records available.\n");
    fclose(fp);
}

// Search for a specific student by roll number
void searchStudent() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) {
        printf("\nNo student records found.\n");
        return;
    }

    int targetRoll;
    printf("\nEnter Roll Number to search: ");
    scanf("%d", &targetRoll);

    Student s;
    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.rollNo == targetRoll) {
            printf("\n--- Detailed Student Report ---\n");
            printf("Roll No    : %d\n", s.rollNo);
            printf("Name       : %s\n", s.name);
            for (int i = 0; i < MAX_SUBJECTS; i++) {
                printf("Subject %d  : %.1f\n", i + 1, s.marks[i]);
            }
            printf("Total      : %.1f / %d\n", s.total, MAX_SUBJECTS * 100);
            printf("Percentage : %.2f%%\n", s.percentage);
            printf("Grade      : %s\n", s.grade);
            printf("Status     : %s\n", s.status);
            fclose(fp);
            return;
        }
    }

    printf("Student with Roll Number %d not found.\n", targetRoll);
    fclose(fp);
}

// Update marks for an existing student
void updateStudent() {
    FILE *fp = fopen(FILE_NAME, "rb+");
    if (!fp) {
        printf("\nNo student records found.\n");
        return;
    }

    int targetRoll;
    printf("\nEnter Roll Number to update: ");
    scanf("%d", &targetRoll);

    Student s;
    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.rollNo == targetRoll) {
            printf("Updating marks for %s (Roll No: %d)\n", s.name, s.rollNo);
            inputMarks(&s);
            calculateResult(&s);

            fseek(fp, -(long)sizeof(Student), SEEK_CUR);
            fwrite(&s, sizeof(Student), 1, fp);
            fclose(fp);
            printf("Record updated successfully!\n");
            return;
        }
    }

    printf("Student with Roll Number %d not found.\n", targetRoll);
    fclose(fp);
}

// Delete a student record
void deleteStudent() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) {
        printf("\nNo student records found.\n");
        return;
    }

    int targetRoll;
    printf("\nEnter Roll Number to delete: ");
    scanf("%d", &targetRoll);

    FILE *temp = fopen("temp.dat", "wb");
    if (!temp) {
        printf("Error creating temporary file.\n");
        fclose(fp);
        return;
    }

    Student s;
    bool found = false;
    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.rollNo == targetRoll) {
            found = true;
        } else {
            fwrite(&s, sizeof(Student), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);

    if (found) printf("Record for Roll Number %d deleted successfully.\n", targetRoll);
    else printf("Student with Roll Number %d not found.\n", targetRoll);
}

int main() {
    int choice;
    while (true) {
        printf("\n=== Student Result Management System ===\n");
        printf("1. Add Student Record\n");
        printf("2. Display All Records\n");
        printf("3. Search Student by Roll No\n");
        printf("4. Update Student Marks\n");
        printf("5. Delete Student Record\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number (1-6).\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAll(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: printf("Exiting program. Goodbye!\n"); return 0;
            default: printf("Invalid choice! Select between 1 and 6.\n");
        }
    }
}
