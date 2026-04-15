#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "stdrecords.txt"
#define MAX_COURSES 5
#define MAX_INPUT_LENGTH 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    char course_name[50];
    int credits;
    float grade;
} Record;

typedef struct {
    char name[MAX_NAME_LENGTH + 1];
    char id_num[10];
    int num_courses;
    Record courses[MAX_COURSES];
    float gpa;
} Stud;

void add_student_record();
void display_student_records();
void save_to_file();
void load_from_file();

Stud *students = NULL;
int total_students = 0;

int main() {

    int choice;

    do {
        printf("1. Add Student Record\n");
        printf("2. Display Student Records\n");
        printf("3. Save to File\n");
        printf("4. Load from File\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }
        getchar();

        switch (choice) {
            case 1:
                add_student_record();
                break;
            case 2:
                display_student_records();
                break;
            case 3:
                save_to_file();
                break;
            case 4:
                load_from_file();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    free(students);
    return 0;
}

void add_student_record() {
    Stud *new_memory = realloc(students, (total_students + 1) * sizeof(Stud));
    if (new_memory == NULL) {
        perror("Memory allocation failed");
        return;
    }
    students = new_memory;

    Stud *new_student = &students[total_students];
    memset(new_student, 0, sizeof(Stud));

    char input[MAX_INPUT_LENGTH];

    
    printf("Enter student name: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;
    strncpy(new_student->name, input, MAX_NAME_LENGTH);
    new_student->name[MAX_NAME_LENGTH] = '\0';

    printf("Enter student ID number: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0;
    strncpy(new_student->id_num, input, sizeof(new_student->id_num) - 1);
    new_student->id_num[sizeof(new_student->id_num) - 1] = '\0';

    printf("Enter number of courses (1-%d): ", MAX_COURSES);
    if (scanf("%d", &new_student->num_courses) != 1 || new_student->num_courses < 1 || new_student->num_courses > MAX_COURSES) {
        printf("Invalid number of courses. Please enter a value between 1 and %d.\n", MAX_COURSES);
        while (getchar() != '\n');
        return;
    }
    getchar();

    float total_grade_points = 0.0;
    int total_credits = 0;

    for (int i = 0; i < new_student->num_courses; i++) {
        printf("Enter course details (name, credits, grade): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;

        char *token = strtok(input, ",");
        if (token != NULL) {
            strncpy(new_student->courses[i].course_name, token, sizeof(new_student->courses[i].course_name) - 1);
            new_student->courses[i].course_name[sizeof(new_student->courses[i].course_name) - 1] = '\0';
        }

        token = strtok(NULL, ",");
        if (token != NULL) {
            int credits = atoi(token);
            new_student->courses[i].credits = (credits > 0) ? credits : 0;
            total_credits += new_student->courses[i].credits;
        }

        token = strtok(NULL, ",");
        if (token != NULL) {
            float grade = atof(token);
            new_student->courses[i].grade = (grade >= 0.0 && grade <= 100.0) ? grade : 0.0;
            total_grade_points += new_student->courses[i].credits * new_student->courses[i].grade;
        }
    }

    new_student->gpa = (total_credits > 0) ? (total_grade_points / total_credits) : 0.0;
    total_students++;
}

void display_student_records() {
    printf("Student Records:\n");
    if (total_students == 0) {
        printf("\nNo students recorded yet.\n");
        return;
    }

    printf("\nList of student records:\n\n");

    for (int i = 0; i < total_students; i++) {
        Stud *student = &students[i];
        printf("Student Name: %.50s\n", student->name);
        printf("Student ID: %s\n", student->id_num);
        printf("Number of Courses: %d\n", student->num_courses);
        printf("GPA: %.2f\n", student->gpa);

        for (int j = 0; j < student->num_courses; j++) {
            printf(" %d. Course Name: %s, Credits: %d, Grade: %.2f\n",
                   j + 1,
                   student->courses[j].course_name,
                   student->courses[j].credits,
                   student->courses[j].grade);
        }
        printf("\n");
    }
}

void save_to_file() {
    FILE *file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        perror("Error opening file for writing");
        return;
    }

    for (int i = 0; i < total_students; i++) {
        Stud *student = &students[i];
        fprintf(file, "%.50s,%s,%d,%.2f", student->name, student->id_num, student->num_courses, student->gpa);

        for (int j = 0; j < student->num_courses; j++) {
            fprintf(file, ",%s,%d,%.2f",
                    student->courses[j].course_name,
                    student->courses[j].credits,
                    student->courses[j].grade);
        }
        fprintf(file, "\n");
    }

    fclose(file);
    printf("Records saved to file.\n");
}

void load_from_file() {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        printf("No students recorded yet.\n");
        return;
    }

    char line[MAX_INPUT_LENGTH];
    int records_loaded = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        if (line[0] == '\n' || line[0] == '\0') {
            continue;
        }

        Stud *new_memory = realloc(students, (total_students + 1) * sizeof(Stud));
        if (new_memory == NULL) {
            perror("Memory allocation failed");
            fclose(file);
            return;
        }
        students = new_memory;

        Stud *student = &students[total_students];
        memset(student, 0, sizeof(Stud));

        char *token = strtok(line, ",");
        if (token != NULL) {
            strncpy(student->name, token, MAX_NAME_LENGTH);
            student->name[MAX_NAME_LENGTH] = '\0';
        }

        token = strtok(NULL, ",");
        if (token != NULL) {
            strncpy(student->id_num, token, sizeof(student->id_num) - 1);
            student->id_num[sizeof(student->id_num) - 1] = '\0';
        }

        token = strtok(NULL, ",");
        if (token != NULL) student->num_courses = atoi(token);

        token = strtok(NULL, ",");
        if (token != NULL) student->gpa = atof(token);

        for (int i = 0; i < student->num_courses; i++) {
            token = strtok(NULL, ",");
            if (token != NULL) strncpy(student->courses[i].course_name, token, sizeof(student->courses[i].course_name) - 1);

            token = strtok(NULL, ",");
            if (token != NULL) student->courses[i].credits = atoi(token);

            token = strtok(NULL, ",");
            if (token != NULL) student->courses[i].grade = atof(token);
        }

        total_students++;
        records_loaded++;
    }

    if (records_loaded == 0) {
        printf("\nNo students recorded yet.\n");
    } else {
        printf("\nRecords loaded from file.\n");
    }

    fclose(file);
}
