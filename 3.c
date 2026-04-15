#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_BOOKS 100
#define FILE_NAME "books.txt"

typedef struct {
    char title[100];
    char author[100];
    int publication_year;
    char isbn[20];
    bool available;
} Book;

int book_count = 0; 
Book *library[MAX_BOOKS];

void addBook() {
    if (book_count < MAX_BOOKS) {
        Book *b = malloc(sizeof(Book));
        if (b == NULL) {
            printf("Memory allocation failed.\n");
            exit(0);
        }

        printf("Enter book title: ");
        getchar();
        fgets(b->title, sizeof(b->title), stdin);
        b->title[strcspn(b->title, "\n")] = '\0';

        printf("Enter author: ");
        fgets(b->author, sizeof(b->author), stdin);
        b->author[strcspn(b->author, "\n")] = '\0';

        printf("Enter publication year: ");
        scanf("%d", &b->publication_year);

        printf("Enter ISBN: ");
        getchar();
        fgets(b->isbn, sizeof(b->isbn), stdin);
        b->isbn[strcspn(b->isbn, "\n")] = '\0';

        b->available = true;
        library[book_count++] = b;

        printf("Book added successfully!\n");
    } else {
        printf("Library is full. Cannot add more books.\n");
    }
}

void listBooks() {
    if (book_count == 0) {
        printf("No books in the library.\n");
        exit(0);
    }

    printf("Available books:\n");
    for (int i = 0; i < book_count; i++) {
        printf("\nTitle: %s\nAuthor: %s\nYear: %d\nISBN: %s\nAvailable: %s\n",
               library[i]->title, library[i]->author, library[i]->publication_year,
               library[i]->isbn, library[i]->available ? "Yes" : "No");
    }
}

void searchByTitle() {
    char title[100];
    printf("Enter the book title to search: ");
    getchar();
    fgets(title, sizeof(title), stdin);
    title[strcspn(title, "\n")] = '\0';

    for (int i = 0; i < book_count; i++) {
        if (strcmp(library[i]->title, title) == 0) {
            printf("Book found:\nTitle: %s\nAuthor: %s\nYear: %d\nISBN: %s\nAvailable: %s\n",
                   library[i]->title, library[i]->author, library[i]->publication_year,
                   library[i]->isbn, library[i]->available ? "Yes" : "No");
            return;
        }
    }
    printf("Book with title '%s' not found.\n", title);
}

void searchByAuthor() {
    char author[100];
    printf("Enter the author name to search: ");
    getchar();
    fgets(author, sizeof(author), stdin);
    author[strcspn(author, "\n")] = '\0';

    int found = 0;
    printf("Books by '%s':\n", author);
    for (int i = 0; i < book_count; i++) {
        if (strcmp(library[i]->author, author) == 0) {
            printf("Title: %s, Year: %d, ISBN: %s, Available: %s\n",
                   library[i]->title, library[i]->publication_year, library[i]->isbn,
                   library[i]->available ? "Yes" : "No");
            found = 1;
        }
    }
    if (!found) {
        printf("No books found by '%s'.\n", author);
    }
}

void updateAvailability() {
    char title[100];
    printf("Enter the title of the book to mark as borrowed/returned: ");
    getchar();
    fgets(title, sizeof(title), stdin);
    title[strcspn(title, "\n")] = '\0';

    for (int i = 0; i < book_count; i++) {
        if (strcmp(library[i]->title, title) == 0) {
            library[i]->available = !library[i]->available;
            printf("Book availability updated successfully!\n");
            return;
        }
    }
    printf("Book with title '%s' not found.\n", title);
}

void loadFromFile() {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        printf("Error opening file '%s'.\n", FILE_NAME);
        return;
    }

    char buffer[300];
    while (book_count < MAX_BOOKS && fgets(buffer, sizeof(buffer), file)) {
        Book *b = malloc(sizeof(Book));
        if (b == NULL) {
            printf("Memory allocation failed.\n");
            fclose(file);
            return;
        }

        int available = 1;
        int line_checker = sscanf(buffer, "%99[^,],%99[^,],%d,%19[^,],%d",
               b->title, b->author, &b->publication_year, b->isbn, &available);
        
        if (line_checker == 5 && (available == 1 || available == 0)) {
            b->available = available;
        } else {
            b->available = 0;
        }

        library[book_count++] = b;
    }
    fclose(file);
    printf("Books loaded from file successfully.\n");
}


void save_to_file() {
    FILE *file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        printf("Error opening file '%s'.\n", FILE_NAME);
        exit(0);
    }

    for (int i = 0; i < book_count; i++) {
        fprintf(file, "%s,%s,%d,%s,%d\n", 
                library[i]->title, 
                library[i]->author, 
                library[i]->publication_year, 
                library[i]->isbn, 
                library[i]->available ? 1 : 0);
    }

    fclose(file);
}


void cleanup() {
    for (int i = 0; i < book_count; i++) {
        free(library[i]);
    }
    book_count = 0;
}

int main() {
    int choice;

    loadFromFile();

    do {
        printf("\nLibrary Management System\n");
        printf("1. Add a new book\n");
        printf("2. List all books\n");
        printf("3. Search for a book by title\n");
        printf("4. Search for books by author\n");
        printf("5. Mark a book as borrowed/returned\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook();
                save_to_file();
                break;
            case 2:
                listBooks();
                save_to_file();
                break;
            case 3:
                searchByTitle();
                break;
            case 4:
                searchByAuthor();
                break;
            case 5:
                updateAvailability();
                break;
            case 6:
                cleanup();
                printf("Exiting the program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}
