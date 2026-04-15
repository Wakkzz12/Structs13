#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ZOD 12
#define FILE_NAME "zod.txt"
#define MAX_INPUT 100

typedef struct {
    char str[50];
} Zodiaxs;

Zodiaxs *zod = NULL;
int str_count = 0;

void strlower(const char *orig, char *res) {
    while (*orig) {
        *res = (*orig >= 'A' && *orig <= 'Z') ? *orig + 32 : *orig;
        orig++;
        res++;
    }
    *res = '\0';
}

int get_zodiac_weight(const char *zodiac) {
    const char *zodiac_names[MAX_ZOD] = {
        "Aries", "Taurus", "Gemini", "Cancer", "Leo", 
        "Virgo", "Libra", "Scorpio", "Sagittarius", 
        "Capricorn", "Aquarius", "Pisces"
    };

    char lower_zodiac[50];
    char lower_input[50];
    strlower(zodiac, lower_input);

    for (int i = 0; i < MAX_ZOD; i++) {
        strlower(zodiac_names[i], lower_zodiac);
        if (strcmp(lower_input, lower_zodiac) == 0) {
            return i + 1; 
        }
    }

    return -1;
}

void load_from_file() {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        printf("Error: Unable to open file '%s'. Please check the file path.\n", FILE_NAME);
        return;
    }

    char line[MAX_INPUT];
    while (fgets(line, sizeof(line), file) != NULL) {
        line[strcspn(line, "\n")] = '\0'; 

        char *token = strtok(line, ", ");
        int valid_line = 1;

        char invalid_entries[MAX_INPUT] = "";
        char weights[MAX_INPUT] = "";

        while (token != NULL) {
            int weight = get_zodiac_weight(token);
            if (weight == -1) {
                valid_line = 0;
                strncat(invalid_entries, token, sizeof(invalid_entries) - strlen(invalid_entries) - 1);
                strncat(invalid_entries, " ", sizeof(invalid_entries) - strlen(invalid_entries) - 1);
            } else if (valid_line) {
                char weight_str[10];
                snprintf(weight_str, sizeof(weight_str), "%d ", weight);
                strncat(weights, weight_str, sizeof(weights) - strlen(weights) - 1);
            }
            token = strtok(NULL, ", ");
        }

        if (valid_line) {
            printf("Weights: %s\n", weights); 
        } else {
            printf("Error: Invalid Entry - %s\n", invalid_entries);
        }
    }

    fclose(file);
}

int main() {
    zod = malloc(sizeof(Zodiaxs));
    if (zod == NULL) {
        printf("Failed to allocate initial memory.\n");
        return 1;
    }

    load_from_file();

    free(zod);
    return 0;
}