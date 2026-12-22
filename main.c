#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.dat"

typedef struct {
    int roll;
    char name[50];
    char course[30];
    float marks;
} Student;

int rollExists(int roll) {
    FILE *fp = fopen(FILE_NAME, "rb");
    Student s;

    if (fp == NULL) return 0;

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll == roll) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void addStudent(void) {
    Student s;
    FILE *fp;

    printf("Enter roll number: ");
    if (scanf("%d", &s.roll) != 1) {
        printf("Invalid roll number.\n");
        while (getchar() != '\n');
        return;
    }
    getchar();

    if (rollExists(s.roll)) {
        printf("A student with this roll number already exists.\n");
        return;
    }

    printf("Enter name: ");
    if (fgets(s.name, sizeof(s.name), stdin) == NULL) return;
    s.name[strcspn(s.name, "\n")] = '\0';

    printf("Enter course: ");
    if (fgets(s.course, sizeof(s.course), stdin) == NULL) return;
    s.course[strcspn(s.course, "\n")] = '\0';

    printf("Enter marks: ");
    if (scanf("%f", &s.marks) != 1) {
        printf("Invalid marks.\n");
        while (getchar() != '\n');
        return;
    }

    fp = fopen(FILE_NAME, "ab");
    if (fp == NULL) {
        printf("Could not open the data file.\n");
        return;
    }

    if (fwrite(&s, sizeof(Student), 1, fp) == 1)
        printf("Student added successfully.\n");
    else
        printf("Could not save student record.\n");

    fclose(fp);
}

void displayStudents(void) {
    Student s;
    FILE *fp = fopen(FILE_NAME, "rb");
    int count = 0;

    if (fp == NULL) {
        printf("No student records found yet.\n");
        return;
    }

    printf("\n--- Student Records ---\n");
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        printf("\nRoll number: %d\n", s.roll);
        printf("Name       : %s\n", s.name);
        printf("Course     : %s\n", s.course);
        printf("Marks      : %.2f\n", s.marks);
        count++;
    }

    if (count == 0) printf("No student records found.\n");
    fclose(fp);
}

void searchStudent(void) {
    Student s;
    int roll, found = 0;
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No student records found yet.\n");
        return;
    }

    printf("Enter roll number to search: ");
    if (scanf("%d", &roll) != 1) {
        printf("Invalid roll number.\n");
        while (getchar() != '\n');
        fclose(fp);
        return;
    }

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll == roll) {
            printf("\nStudent found:\n");
            printf("Roll number: %d\n", s.roll);
            printf("Name       : %s\n", s.name);
            printf("Course     : %s\n", s.course);
            printf("Marks      : %.2f\n", s.marks);
            found = 1;
            break;
        }
    }

    if (!found) printf("Student not found.\n");
    fclose(fp);
}

int main(void) {
    int choice;

    do {
        printf("\n===== STUDENT RECORD MANAGEMENT SYSTEM =====\n");
        printf("1. Add student\n");
        printf("2. Display all students\n");
        printf("3. Search student by roll number\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Please enter a valid number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: printf("Thank you for using the system.\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 4);

    return 0;
}
