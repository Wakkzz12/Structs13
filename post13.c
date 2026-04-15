#include <stdio.h>
#include <stdlib.h>

#define FILE_NAME "post.txt"

void load_from_file() {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    int a, b;
    int z = 10;

    while (fscanf(file, "%d %d", &a, &b) == 2) {
        if (b == 0) {
            fprintf(stderr, "Error: Division by zero is not allowed.\n");
            printf("Skipping %d and %d\n", a,b);
            continue;
        }
        z -= (a / b);
    }

    printf("Final values: a = %d, b = %d, z = %d\n", a, b, z);

    fclose(file);
}

int main() {
    load_from_file();
    return EXIT_SUCCESS;
}
