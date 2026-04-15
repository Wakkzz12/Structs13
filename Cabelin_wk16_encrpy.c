#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORDS 100
#define MAX_LENGTH 50
#define INPUT_FILE "passwords.txt"
#define OUTPUT_FILE "password_analysis.txt"

int calculate_score(char *password){
    int score = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= 'A' && password[i] <= 'Z'){//uppercase
            score = score + 3;
        } else if (password[i] >= 'a' && password[i] <= 'z') {//lowercase
            score = score + 2;
        } else if (password[i] >= '0' && password[i] <= '9') {//numbers 0 - 9
            score = score + 4;
        } else {
            score += 5;//symbols
        }
    }
    return score;
}

const char *get_strength(int score){
    if (score < 30) {
        return "Weak";
    } else if (score < 60) {
        return "Moderate";
    } else {
        return "Strong";
    }
}

int load_passwords_from_file(char passwords[MAX_PASSWORDS][MAX_LENGTH + 1]){
    FILE *file = fopen(INPUT_FILE, "r");
    if (file == NULL) {
        perror("Failed to open input file");
        exit(0);
    }

    int count = 0;//for tracking how many passwords
    while (fgets(passwords[count], MAX_LENGTH + 1, file) && count < MAX_PASSWORDS) {//loop to get the input from file(paswwords.txt)
        passwords[count][strcspn(passwords[count], "\n")] = '\0';
        count++;
    }

    fclose(file);
    return count;
}

void save_results_to_file(char passwords[MAX_PASSWORDS][MAX_LENGTH + 1], int scores[MAX_PASSWORDS], const char *strengths[MAX_PASSWORDS], int count){
    FILE *file = fopen(OUTPUT_FILE, "w");
    if (file == NULL){
        perror("Failed to open output file");
        exit(0);
    }

    //print the results to file (password_analysis.txt)
    for (int i = 0; i < count; i++) {
        fprintf(file, "Password: %s\n", passwords[i]);
        fprintf(file, "Score: %d\n", scores[i]);
        fprintf(file, "Strength: %s\n\n", strengths[i]);
    }

    fclose(file);
}

void pass_generator(){
    char passwords[MAX_PASSWORDS][MAX_LENGTH + 1];//passwords from file
    int scores[MAX_PASSWORDS];//generated score
    const char *strengths[MAX_PASSWORDS];//pointer for get_strength function
    int count = load_passwords_from_file(passwords);

    for (int i = 0; i < count; i++) {
        scores[i] = calculate_score(passwords[i]);
        strengths[i] = get_strength(scores[i]);
    }

    save_results_to_file(passwords, scores, strengths, count);
}

int main(){
    pass_generator();//call the function for generator as well for save
    printf("Results saved to %s\n", OUTPUT_FILE);
    return 0;
}
