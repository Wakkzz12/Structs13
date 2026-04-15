#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IN 100
#define FILE_NAME "clr.txt"

typedef struct {
    int R, G, B;
    double brightn;
} Colors;

Colors *color = NULL;
int all_in_clr = 0;


double calculate_brightness(int R, int G, int B){
    return 0.2126 * R + 0.7152 * G + 0.0722 * B;
}

void load_from_file() {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        printf("Could not open file %s\n", FILE_NAME);
        return;
    }

    char line[MAX_IN];
    int r, g, b;
    double brightn;

    color = (Colors *)realloc(color, MAX_IN * sizeof(Colors));
    if (color == NULL) {
        perror("Memory allocation failed");
        fclose(file);
        return;
    }

    while (fgets(line, MAX_IN, file) != NULL) {
        if (sscanf(line, "%d,%d,%d,%lf", &r, &g, &b, &brightn) == 4) {
            if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
                printf("Invalid RGB values: %s\n", line);
                continue;
            }
            color[all_in_clr++] = (Colors){r, g, b, brightn};
        }
    }
    
    if (all_in_clr == 0) {
        printf("No valid colors loaded from the file.\n");
    } else {
        printf("Loaded %d colors from file.\n", all_in_clr);
    }

    fclose(file);
}

void save_to_file(){
    FILE *file = fopen(FILE_NAME, "w");
    if (file == NULL) {
        perror("Error opening file for writing");
        return;
    }

    for (int i = 0; i < all_in_clr; i++) {
        fprintf(file, "%d,%d,%d,%.2f\n",
                color[i].R, color[i].G, color[i].B, color[i].brightn);
    }

    if (all_in_clr == 0) {
        printf("No colors to save!\n");
    }
    else{
        printf("Saved %d colors to file.\n", all_in_clr);
    }

    fclose(file);
}

void add_clr() {
    int count;
    printf("Enter the number of colors to add: ");
    scanf("%d", &count);

    if (count <= 0 || all_in_clr + count > MAX_IN) {
        printf("Invalid number of colors.\n");
        return;
    }

    color = (Colors *)realloc(color, (all_in_clr + count) * sizeof(Colors));
    if (color == NULL) {
        perror("Memory allocation failed");
        return;
    }

    for (int i = 0; i < count; i++) {
        int r, g, b;
        printf("Enter RGB values for color %d (R G B): ", i + 1);
        scanf("%d %d %d", &r, &g, &b);
        if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
            printf("Invalid RGB values. Try again.\n");
            i--;
            continue;
        }
        color[all_in_clr++] = (Colors){r, g, b, calculate_brightness(r, g, b)};
    }
}

void sort_all_clr(){

    for (int i = 0; i < all_in_clr - 1; i++) {
        for (int j = i + 1; j < all_in_clr; j++) {
            if (color[i].brightn < color[j].brightn) {
                Colors temp = color[i];
                color[i] = color[j];
                color[j] = temp;
            }
        }
    }
}

void disp_all_clr(){

    if (all_in_clr == 0) {
        printf("No colors recorded yet!\n");
        return;
    }

    printf("\nRanked List:\n");
    for (int i = 0; i < all_in_clr; i++) {
        printf("%d. R: %d, G: %d, B: %d - Brightness: %.2f\n",
               i + 1, color[i].R, color[i].G, color[i].B, color[i].brightn);
    }

    if (all_in_clr > 0) {
        printf("\nBrightest Color: R: %d, G: %d, B: %d - Brightness: %.2f\n",
               color[0].R, color[0].G, color[0].B, color[0].brightn);
        printf("Dimmest Color: R: %d, G: %d, B: %d - Brightness: %.2f\n",
               color[all_in_clr - 1].R, color[all_in_clr - 1].G, color[all_in_clr - 1].B, color[all_in_clr - 1].brightn);
    }
}



int main(){

    color = (Colors*)malloc(MAX_IN * sizeof(Colors));

    if(color == NULL){
        printf("Memory not allocated");
        exit(0);
    }

    int choice;

    do {
        printf("\nMenu:\n");
        printf("1. Input colors\n");
        printf("2. Display colors\n");
        printf("3. Load from file\n");
        printf("4. Save to file\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_clr();
                sort_all_clr();
                break;
            case 2:
                disp_all_clr();
                break;
            case 3:
                load_from_file();
                sort_all_clr();
                break;
            case 4:
                save_to_file();
                break;
            case 5:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);

    free(color);
    return 0;
}
