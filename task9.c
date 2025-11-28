#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_MEMBERS 50
#define MAX_BORROWED 3
#define BOOKS_FILE "books.dat"
#define MEMBERS_FILE "members.dat"

struct Book {
    int id;
    char title[100];
    char author[50];
    char isbn[20];
    int year;
    int status;
};

struct Member {
    int id;
    char name[50];
    char contact[20];
    int borrowedBooks[MAX_BORROWED];
    int bookCount;
};

struct Book books[MAX_BOOKS];
struct Member members[MAX_MEMBERS];
int bookCount = 0, memberCount = 0;

void saveBooks() {
    FILE *file = fopen(BOOKS_FILE, "wb");
    fwrite(&bookCount, sizeof(int), 1, file);
    fwrite(books, sizeof(struct Book), bookCount, file);
    fclose(file);
}

void loadBooks() {
    FILE *file = fopen(BOOKS_FILE, "rb");
    if (file) {
        fread(&bookCount, sizeof(int), 1, file);
        fread(books, sizeof(struct Book), bookCount, file);
        fclose(file);
    }
}

void saveMembers() {
    FILE *file = fopen(MEMBERS_FILE, "wb");
    fwrite(&memberCount, sizeof(int), 1, file);
    fwrite(members, sizeof(struct Member), memberCount, file);
    fclose(file);
}

void loadMembers() {
    FILE *file = fopen(MEMBERS_FILE, "rb");
    if (file) {
        fread(&memberCount, sizeof(int), 1, file);
        fread(members, sizeof(struct Member), memberCount, file);
        fclose(file);
    }
}

void addBook() {
    printf("Enter book details:\n");
    printf("ID: "); scanf("%d", &books[bookCount].id);
    printf("Title: "); scanf("%s", books[bookCount].title);
    printf("Author: "); scanf("%s", books[bookCount].author);
    printf("ISBN: "); scanf("%s", books[bookCount].isbn);
    printf("Year: "); scanf("%d", &books[bookCount].year);
    books[bookCount].status = 1;
    bookCount++;
    saveBooks();
}

void addMember() {
    printf("Enter member details:\n");
    printf("ID: "); scanf("%d", &members[memberCount].id);
    printf("Name: "); scanf("%s", members[memberCount].name);
    printf("Contact: "); scanf("%s", members[memberCount].contact);
    members[memberCount].bookCount = 0;
    memberCount++;
    saveMembers();
}

void issueBook() {
    int memberId, bookId;
    printf("Enter member ID: "); scanf("%d", &memberId);
    printf("Enter book ID: "); scanf("%d", &bookId);
    
    int memberIndex = -1, bookIndex = -1;
    
    for (int i = 0; i < memberCount; i++) {
        if (members[i].id == memberId) {
            memberIndex = i;
            break;
        }
    }
    
    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == bookId && books[i].status == 1) {
            bookIndex = i;
            break;
        }
    }
    
    if (memberIndex != -1 && bookIndex != -1 && 
        members[memberIndex].bookCount < MAX_BORROWED) {
        
        members[memberIndex].borrowedBooks[members[memberIndex].bookCount] = bookId;
        members[memberIndex].bookCount++;
        books[bookIndex].status = 0;
        
        saveBooks();
        saveMembers();
        printf("Book issued successfully!\n");
    } else {
        printf("Cannot issue book!\n");
    }
}

void searchBooks() {
    char query[100];
    printf("Enter title or author to search: ");
    scanf("%s", query);
    
    for (int i = 0; i < bookCount; i++) {
        if (strstr(books[i].title, query) || strstr(books[i].author, query)) {
            printf("ID: %d, Title: %s, Author: %s, Status: %s\n",
                   books[i].id, books[i].title, books[i].author,
                   books[i].status ? "Available" : "Borrowed");
        }
    }
}

int main() {
    loadBooks();
    loadMembers();
    
    int choice;
    do {
        printf("\n1. Add Book\n2. Add Member\n3. Issue Book\n");
        printf("4. Search Books\n5. Exit\nChoice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: addBook(); break;
            case 2: addMember(); break;
            case 3: issueBook(); break;
            case 4: searchBooks(); break;
        }
    } while(choice != 5);
    
    return 0;
}