#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 50
#define MAX_WORD 50
#define FILE_NAME "palindromes.txt"

typedef struct {
    char str[MAX_INPUT];
} Pal;

Pal *word = NULL;
int wordcount = 0;

char mirror_letnum(char let) {

    switch (let) {
        //char that has no reverse
        case 'A': 
            case 'H': 
                case 'I': 
                    case 'M': 
                        case 'O':
                            case 'T': 
                                case 'U': 
                                    case 'V': 
                                        case 'W': 
                                            case 'X':
                                                case 'Y': 
                                                    return let;
        //char that has a reverse
        case '1': 
            return '1';
        case '8': 
            return '8';
        case '0': 
            return '0';
        case 'E': 
            return '3'; 
        case '3': 
            return 'E';
        case 'J': 
            return 'L'; 
        case 'L': 
            return 'J';
        case 'S': 
            return '2'; 
        case '2': 
            return 'S';
        case 'Z': 
            return '5'; 
        case '5': 
            return 'Z';
        default: 
            return '\0';
    }
}

int is_palindrome(char *str){
    
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1]) {
            return 0;
        }
    }
    return 1;
}

int is_mirrored_string(char *str){

    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        char mirrored_char = mirror_letnum(str[len - i - 1]);
        if (mirrored_char == '\0' || str[i] != mirrored_char) {
            return 0;
        }
    }
    return 1;
}

int is_mirrored_palindrome(char *str){

    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - i - 1] || !mirror_letnum(str[i])){
            return 0; 
        }
    }
    
    return 1;
}

void load_to_file(){
    
    FILE *file = fopen(FILE_NAME, "r");
    if (!file) {
        printf("File not found. Starting with an empty collection.\n");
        return;
    }

    Pal temp;
    while (wordcount < MAX_WORD && fscanf(file, "%s\n", temp.str) == 1) {
        Pal *new_word = realloc(word, (wordcount + 1) * sizeof(Pal));
        if (new_word == NULL) {
            printf("Failed to allocate memory.\n");
            fclose(file);
            return;
        }

        word = new_word;
        word[wordcount++] = temp;
    }

    fclose(file);
}

void word_checking(){

    printf("\n");
    
    for (int i = 0; i < wordcount; i++) {
        char *word_placeholder = word[i].str;

        if (is_mirrored_palindrome(word_placeholder)) {
            printf("%s -- is a mirrored palindrome\n\n", word_placeholder);
        } else if (is_palindrome(word_placeholder)) {
            printf("%s -- is a regular palindrome\n\n", word_placeholder);
        } else if (is_mirrored_string(word_placeholder)) {
            printf("%s -- is a mirrored string\n\n", word_placeholder);
        } else {
            printf("%s -- is not a palindrome\n\n", word_placeholder);
        }
    }
}

int main(){

    word = malloc(MAX_WORD * sizeof(Pal));
    if (word == NULL) {
        printf("Failed to allocate memory.\n");
        exit(0);
    }

    load_to_file();
    word_checking();

    free(word);
    return 0;
}
