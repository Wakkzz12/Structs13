#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_COLORS 100
#define FILE_NAME "colors.txt"

typedef struct {
    int r, g, b;
    double brightness;
} Color;

Color colors[MAX_COLORS];
int color_count = 0;

double calculate_brightness(int r, int g, int b) {
    return 0.2126 * r + 0.7152 * g + 0.0722 * b;
}

int input_colors(Color colors[], int max_colors) {
    int count;
    printf("Enter the number of colors: ");
    scanf("%d", &count);

    if (count > max_colors) {
        printf("Error: Maximum number of colors is %d.\n", max_colors);
        count = max_colors;
    }

    for (int i = 0; i < count; i++) {
        printf("Enter RGB values for color %d (format: R G B): ", i + 1);
        scanf("%d %d %d", &colors[i].r, &colors[i].g, &colors[i].b);
        colors[i].brightness = calculate_brightness(colors[i].r, colors[i].g, colors[i].b);
    }

    return count;
}

int load_colors_from_file(Color colors[], int max_colors) {
    FILE *file = fopen(FILE_NAME, "r");
    if (!file) {
        printf("Error: Could not open file '%s'\n", FILE_NAME);
        return -1;
    }

    char line[256];
    int count = 0;

    while (fgets(line, sizeof(line), file) && count < max_colors) {
        char *token;
        int r, g, b;

        token = strtok(line, ",");
        if (token == NULL){
            continue;
        }
        r = atoi(token);

        token = strtok(NULL, ",");
        if (token == NULL){
            continue;
        }
        g = atoi(token);

        token = strtok(NULL, ",");
        if (token == NULL){
            continue;
        }
        b = atoi(token);

        if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
            printf("Warning: Invalid RGB values on line: %s\n", line);
            continue;
        }

        colors[count].r = r;
        colors[count].g = g;
        colors[count].b = b;
        colors[count].brightness = calculate_brightness(r, g, b);
        count++;
    }

    fclose(file);
    return count;
}

void save_colors_to_file(const Color colors[], int count) {
    FILE *file = fopen(FILE_NAME, "w");
    if (!file) {
        printf("Error: Could not open file '%s' for writing\n", FILE_NAME);
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%d,%d,%d\n", colors[i].r, colors[i].g, colors[i].b);
    }

    fclose(file);
    printf("Colors saved to '%s'\n", FILE_NAME);
}

void sort_colors_by_brightness(Color colors[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (colors[i].brightness < colors[j].brightness) {
                Color temp = colors[i];
                colors[i] = colors[j];
                colors[j] = temp;
            }
        }
    }
}

void display_colors(const Color colors[], int count){

    printf("\nRanked List:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. R: %d, G: %d, B: %d - Brightness: %.2f\n",
               i + 1, colors[i].r, colors[i].g, colors[i].b, colors[i].brightness);
    }
    if (count > 0) {
        printf("\nBrightest Color: R: %d, G: %d, B: %d - Brightness: %.2f\n",
               colors[0].r, colors[0].g, colors[0].b, colors[0].brightness);
        printf("Dimmest Color: R: %d, G: %d, B: %d - Brightness: %.2f\n",
               colors[count - 1].r, colors[count - 1].g, colors[count - 1].b, colors[count - 1].brightness);
    }
}

int main(){

    int choice;

    while (true) {
        printf("\nMenu:\n");
        printf("1. Input colors\n");
        printf("2. Display colors\n");
        printf("3. Load from file\n");
        printf("4. Save to file\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            color_count = input_colors(colors, MAX_COLORS);
            sort_colors_by_brightness(colors, color_count);
        }
        else if(choice == 2){
             display_colors(colors, color_count);
        }
        else if (choice == 3) {
            color_count = load_colors_from_file(colors, MAX_COLORS);
            if (color_count > 0) {
            sort_colors_by_brightness(colors, color_count);
            }
        }
        else if (choice == 4) {
            save_colors_to_file(colors, color_count);
        } 
        else if (choice == 5) {
            printf("Exiting program.\n");
            break;
        } 
        else {
            printf("Invalid choice. Please try again.\n");
            break;
        }
    }

    return 0;
}
