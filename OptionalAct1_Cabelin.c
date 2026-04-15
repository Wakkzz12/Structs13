#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 50
#define FILE_NAME "movies.txt"

typedef struct {
    char title[100];
    char director[100];
    int release_year;
    char genre[50];
    float rating;
} Movie;

Movie* movie_collection = NULL;
int movie_count = 0;

void add_movie();
void display_movies();
void search_by_genre();
void list_by_director();
void list_top_rated_movies();
void save_movies_to_file();
void load_movies_from_file();


int main(){

    movie_collection = malloc(MAX_MOVIES * sizeof(Movie));

    if (movie_collection == NULL){
        printf("Memory allocation failed.\n");
        exit(0);
    }
    
    load_movies_from_file();

    int choice;
    do {
        printf("\nMovie Collection Manager\n");
        printf("1. Add a movie\n");
        printf("2. Display all movies\n");
        printf("3. Search movies by genre\n");
        printf("4. List movies by director\n");
        printf("5. List top-rated movies\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: add_movie(); 
                break;
            case 2: display_movies();
                break;
            case 3: search_by_genre(); 
                break;
            case 4: list_by_director(); 
                break;
            case 5: list_top_rated_movies(); 
                break;
            case 6: save_movies_to_file(); 
                break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    free(movie_collection);
    return 0;
}


void add_movie(){

    if (movie_count >= MAX_MOVIES) {
        printf("Movie collection is full.\n");
        return;
    }

    Movie *temp = realloc(movie_collection, (movie_count + 1) * sizeof(Movie));
    if (temp == NULL) {
        printf("Failed to allocate memory for new movie.\n");
        return;
    }
    movie_collection = temp;

    Movie new_movie;

    printf("Enter movie title: ");
    fgets(new_movie.title, sizeof(new_movie.title), stdin);
    new_movie.title[strcspn(new_movie.title, "\n")] = '\0';

    printf("Enter director: ");
    fgets(new_movie.director, sizeof(new_movie.director), stdin);
    new_movie.director[strcspn(new_movie.director, "\n")] = '\0';

    printf("Enter release year: ");
    scanf("%d", &new_movie.release_year);
    getchar();

    printf("Enter genre: ");
    fgets(new_movie.genre, sizeof(new_movie.genre), stdin);
    new_movie.genre[strcspn(new_movie.genre, "\n")] = '\0';

    printf("Enter rating (1.0 - 5.0): ");
    while (scanf("%f", &new_movie.rating) != 1 || new_movie.rating < 1.0 || new_movie.rating > 5.0) {
        printf("Invalid input. Please enter a rating between 1.0 and 5.0: ");
        while(getchar() != '\n'); 
    }
    getchar();

    movie_collection[movie_count++] = new_movie;
    printf("Movie added successfully!\n");
}

void display_movies(){

    if (movie_count == 0){
        printf("No movies in the collection.\n");
        return;
    }
    for (int i = 0; i < movie_count; i++) {
        printf("\nTitle: %s\n Director: %s \n Year: %d\n Genre: %s\n  Rating: %.1f\n\n",
               movie_collection[i].title,
               movie_collection[i].director,
               movie_collection[i].release_year,
               movie_collection[i].genre,
               movie_collection[i].rating);
    }

   
}

void search_by_genre(){

    char genre[50];
    printf("Enter genre to search: ");
    fgets(genre, sizeof(genre), stdin);
    genre[strcspn(genre, "\n")] = '\0';

    int found = 0;
    for (int i = 0; i < movie_count; i++) {
        if (strcmp(movie_collection[i].genre, genre) == 0) {
            printf("\nTitle: %s\n Director: %s\n Year: %d\n Rating: %.1f\n\n",
                   movie_collection[i].title,
                   movie_collection[i].director,
                   movie_collection[i].release_year,
                   movie_collection[i].rating);
            found = 1;
        }
    }
    if (!found) {
        printf("No movies found in the genre %s.\n", genre);
    }
}

void list_by_director(){

    char director[100];
    printf("Enter director's name: ");
    fgets(director, sizeof(director), stdin);
    director[strcspn(director, "\n")] = '\0';

    int found = 0;
    for (int i = 0; i < movie_count; i++) {
        if (strcmp(movie_collection[i].director, director) == 0) {
            printf("Title: %s, Year: %d, Rating: %.1f\n",
            movie_collection[i].title,
            movie_collection[i].release_year,
            movie_collection[i].rating);
            found = 1;
        }
    }
    if (!found) {
        printf("No movies found by director %s.\n", director);
    }
}

void list_top_rated_movies() {
    float threshold;
    printf("Enter minimum rating threshold (1.0 to 5.0 only!): ");
    
    while (scanf("%f", &threshold) != 1 || threshold < 1.0 || threshold > 5.0) {
        printf("Invalid input. Please enter a rating between 1.0 and 5.0: ");
        while (getchar() != '\n'); 
    }
    getchar();
    
    int found = 0;
    for (int i = 0; i < movie_count; i++) { 
        if (movie_collection[i].rating >= threshold) {
            printf("Title: %s, Director: %s, Year: %d, Rating: %.1f\n",
                   movie_collection[i].title,
                   movie_collection[i].director,
                   movie_collection[i].release_year,
                   movie_collection[i].rating);
            found = 1;
        }
    }
    if (!found) {
        printf("No movies found with rating above %.1f.\n", threshold);
    }
}


void save_movies_to_file(){

    FILE *file = fopen(FILE_NAME, "w");
    if (!file) {
        printf("Error saving movies to file.\n");
        return;
    }

    for (int i = 0; i < movie_count; i++) {
        fprintf(file, "%s,%s,%d,%s,%.1f\n", 
                movie_collection[i].title,
                movie_collection[i].director,
                movie_collection[i].release_year,
                movie_collection[i].genre,
                movie_collection[i].rating);
    }
    
    fclose(file);
}

void load_movies_from_file(){

    FILE *file = fopen(FILE_NAME, "r");
    if (!file) {
        printf("File not found. Starting with an empty collection.\n");
        return;
    }
    
    Movie temp;
    while (movie_count < MAX_MOVIES && 
           fscanf(file, "%99[^,],%99[^,],%d,%49[^,],%f\n",
                  temp.title, temp.director, &temp.release_year, temp.genre, &temp.rating) == 5){

        Movie *new_collection = realloc(movie_collection, (movie_count + 1) * sizeof(Movie));

        if (new_collection == NULL) {
            printf("Failed to allocate memory.\n");
            fclose(file);
            return;
        }
        movie_collection = new_collection;
        movie_collection[movie_count++] = temp;
    }

    if (movie_count == 0) {
        printf("\nNo students recorded yet.\n");
    } else {
        printf("\nRecords loaded from file.\n");
    }
    
    fclose(file);
}
