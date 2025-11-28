#include <stdio.h>
#include <string.h>

struct Movie {
    char title[50];
    char genre[20];
    char director[30];
    int year;
    float rating;
};

void addMovie(struct Movie *m) {
    printf("Enter title: "); 
    scanf(" %[^\n]", m->title);  // Read until newline
    
    printf("Enter genre: "); 
    scanf(" %[^\n]", m->genre);
    
    printf("Enter director: "); 
    scanf(" %[^\n]", m->director);
    
    printf("Enter year: "); 
    scanf("%d", &m->year);
    
    printf("Enter rating: "); 
    scanf("%f", &m->rating);
}

void displayMovie(struct Movie m) {
    printf("%s (%d) - %s\nDirector: %s\nRating: %.1f\n\n",
           m.title, m.year, m.genre, m.director, m.rating);
}

void searchByGenre(struct Movie movies[], int count, char genre[]) {
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(movies[i].genre, genre) == 0) {
            displayMovie(movies[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("No movies found in genre: %s\n", genre);
    }
}

int main() {
    struct Movie movies[10];
    int count = 0;
    int choice;
    
    do {
        printf("\nMovie Management System\n");
        printf("1. Add Movie\n");
        printf("2. Display All Movies\n");
        printf("3. Search by Genre\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                if (count < 10) {
                    addMovie(&movies[count++]);
                    printf("Movie added successfully!\n");
                } else {
                    printf("Movie database is full!\n");
                }
                break;
                
            case 2:
                if (count == 0) {
                    printf("No movies in database!\n");
                } else {
                    printf("\nAll Movies:\n");
                    for (int i = 0; i < count; i++) {
                        printf("Movie %d:\n", i+1);
                        displayMovie(movies[i]);
                    }
                }
                break;
                
            case 3:
                if (count == 0) {
                    printf("No movies in database!\n");
                } else {
                    char genre[20];
                    printf("Enter genre to search: ");
                    scanf(" %[^\n]", genre);
                    searchByGenre(movies, count, genre);
                }
                break;
                
            case 4:
                printf("Goodbye!\n");
                break;
                
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while(choice != 4);
    
    return 0;
}