#include <stdio.h>
#include <math.h>

#define MAX_LINE 100
#define FILE_NAME "armstr.txt"

int is_armstrong(int num) {
    int original_num = num, sum = 0, digits = 0;

    while (original_num != 0) {
        original_num /= 10;
        digits++;
    }

    original_num = num;

    while (original_num != 0) {
        int digit = original_num % 10;
        sum += (int)pow(digit, digits);
        original_num /= 10;
    }

    return sum == num;
}

void load_from_file(){
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE];

    while (fgets(line, MAX_LINE, file) != NULL) {
        int num = atof(line); 
        if (is_armstrong(num)) {
            printf("%d\n", num);
        }
    }

    fclose(file);
}

int main() {
    load_from_file();
    return 0;
}
