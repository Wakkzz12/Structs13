#include <stdio.h>
#include <string.h>

// Define the Student struct using typedef
typedef struct {
    char name[100];
    char id[20];  // ID as a string to allow special characters like '-'
    char course[100];
} Student;

// Function to input student details
Student inputStudent() {
    
    Student s;
    printf("Enter student's name: ");
    getchar();  // To consume the newline character left by the previous input
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0';  // Remove the newline character

    printf("Enter student's ID number: ");
    fgets(s.id, sizeof(s.id), stdin);  // ID as a string
    s.id[strcspn(s.id, "\n")] = '\0';  // Remove the newline character

    printf("Enter student's course: ");
    fgets(s.course, sizeof(s.course), stdin);
    s.course[strcspn(s.course, "\n")] = '\0';  // Remove the newline character

    return s;
}

// Function to display student details
void displayStudent(Student s) {
    printf("\nStudent Name: %s\n", s.name);
    printf("ID Number: %s\n", s.id);  // Display ID as string
    printf("Course: %s\n", s.course);
}

// Function to find a student by their ID number
void findStudentByID(Student students[], int n, char id[]) {
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(students[i].id, id) == 0) {
            printf("Student found:\n");
            displayStudent(students[i]);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("No student found with ID number %s.\n", id);
    }
}

// Function to find a student by their name
void findStudentByName(Student students[], int n, char name[]) {
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(students[i].name, name) == 0) {
            printf("Student found:\n");
            displayStudent(students[i]);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("No student found with name '%s'.\n", name);
    }
}

int main() {
    int n = 0, choice;
    char searchID[20];
    char searchName[100];
    Student students[100];  // Adjust size as needed
    char continueInput;

    do {
        // Prompt for how many students to enter
        printf("How many students would you like to enter? ");
        scanf("%d", &n);
        
        // Input student details
        for (int i = 0; i < n; i++) {
            printf("\nEnter details for student %d:\n", i + 1);
            students[i] = inputStudent();
        }

        // Ask the user how they would like to search
        do {
            printf("\nWould you like to search by:\n1. ID Number\n2. Name\nEnter choice (1 or 2): ");
            scanf("%d", &choice);

            // Perform the search based on user choice
            if (choice == 1) {
                printf("Enter the student's ID number to search: ");
                getchar(); // To consume the newline character left by the previous input
                fgets(searchID, sizeof(searchID), stdin);
                searchID[strcspn(searchID, "\n")] = '\0';  // Remove newline character
                findStudentByID(students, n, searchID);
            } else if (choice == 2) {
                printf("Enter the student's name to search: ");
                getchar(); // To consume the newline character left by the previous input
                fgets(searchName, sizeof(searchName), stdin);
                searchName[strcspn(searchName, "\n")] = '\0';  // Remove newline character
                findStudentByName(students, n, searchName);
            } else {
                printf("Invalid choice.\n");
            }

            // Ask if the user wants to search again
            printf("\nDo you want to search for another student? (Y/N): ");
            getchar(); // To consume the newline character left by the previous input
            continueInput = getchar();

        } while (continueInput == 'Y' || continueInput == 'y'); // Continue searching if user enters 'Y' or 'y'

        // Ask if the user wants to continue adding more students
        printf("\nDo you want to add more students? (Y/N): ");
        getchar(); // To consume the newline character left by the previous input
        continueInput = getchar();
        
    } while (continueInput == 'Y' || continueInput == 'y');  // Continue if user enters 'Y' or 'y'

    return 0;
}
