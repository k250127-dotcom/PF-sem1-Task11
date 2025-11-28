#include <stdio.h>
#include <string.h>

struct Date {
    int day;
    int month;
    int year;
};

struct Address {
    int houseNo;
    char street[50];
    char city[30];
    char postalCode[10];
};

struct Course {
    char code[10];
    char name[50];
    int creditHours;
    char grade;
};

struct Student {
    int id;
    char name[50];
    struct Date dob;
    struct Address address;
    struct Course courses[5];
    float cgpa;
};

void addStudent(struct Student students[], int *count) {
    printf("Enter Student ID: ");
    scanf("%d", &students[*count].id);
    printf("Enter Name: ");
    scanf(" %[^\n]", students[*count].name);  // Fixed for spaces
    printf("Enter Date of Birth (dd mm yyyy): ");
    scanf("%d %d %d", &students[*count].dob.day, 
                       &students[*count].dob.month, 
                       &students[*count].dob.year);
    printf("Enter Address (houseNo street city postalCode): ");
    scanf("%d %s %s %s", &students[*count].address.houseNo,
                         students[*count].address.street,
                         students[*count].address.city,
                         students[*count].address.postalCode);
    
    printf("Enter 5 courses (code name creditHours grade):\n");
    for(int i = 0; i < 5; i++) {
        printf("Course %d: ", i+1);
        scanf("%s %s %d %c", students[*count].courses[i].code,
                             students[*count].courses[i].name,
                             &students[*count].courses[i].creditHours,
                             &students[*count].courses[i].grade);
    }
    
    // Calculate CGPA immediately after adding
    students[*count].cgpa = calculateCGPA(&students[*count]);
    (*count)++;
    printf("Student added successfully!\n");
}

float calculateCGPA(struct Student *s) {
    float totalPoints = 0;
    int totalCredits = 0;
    
    for(int i = 0; i < 5; i++) {
        float gradePoint;
        switch(s->courses[i].grade) {
            case 'A': case 'a': gradePoint = 4.0; break;
            case 'B': case 'b': gradePoint = 3.0; break;
            case 'C': case 'c': gradePoint = 2.0; break;
            case 'D': case 'd': gradePoint = 1.0; break;
            default: gradePoint = 0.0;
        }
        totalPoints += gradePoint * s->courses[i].creditHours;
        totalCredits += s->courses[i].creditHours;
    }
    
    if (totalCredits == 0) return 0.0;  // Prevent division by zero
    return totalPoints / totalCredits;
}

void updateAllCGPA(struct Student students[], int count) {
    for(int i = 0; i < count; i++) {
        students[i].cgpa = calculateCGPA(&students[i]);
    }
}

void searchByID(struct Student students[], int count, int id) {
    int found = 0;
    for(int i = 0; i < count; i++) {
        if(students[i].id == id) {
            printf("Student Found:\n");
            displayStudent(students[i]);  // Show full details
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Student with ID %d not found.\n", id);
    }
}

void displayHighCGPA(struct Student students[], int count, float threshold) {
    int found = 0;
    printf("Students with CGPA > %.2f:\n", threshold);
    for(int i = 0; i < count; i++) {
        if(students[i].cgpa > threshold) {
            printf("ID: %d, Name: %s, CGPA: %.2f\n", 
                   students[i].id, students[i].name, students[i].cgpa);
            found = 1;
        }
    }
    if (!found) {
        printf("No students found with CGPA above %.2f\n", threshold);
    }
}

int compareDates(struct Date d1, struct Date d2) {
    if(d1.year != d2.year) return d1.year - d2.year;
    if(d1.month != d2.month) return d1.month - d2.month;
    return d1.day - d2.day;
}

void findOldestYoungest(struct Student students[], int count) {
    if (count == 0) {
        printf("No students in database!\n");
        return;
    }
    
    int oldest = 0, youngest = 0;
    
    for(int i = 1; i < count; i++) {
        if(compareDates(students[i].dob, students[oldest].dob) < 0) {
            oldest = i;
        }
        if(compareDates(students[i].dob, students[youngest].dob) > 0) {
            youngest = i;
        }
    }
    
    printf("Oldest Student: %s (Born: %d/%d/%d)\n", 
           students[oldest].name, students[oldest].dob.day, 
           students[oldest].dob.month, students[oldest].dob.year);
    printf("Youngest Student: %s (Born: %d/%d/%d)\n", 
           students[youngest].name, students[youngest].dob.day, 
           students[youngest].dob.month, students[youngest].dob.year);
}

void displayStudent(struct Student s) {
    printf("\nStudent Details:\n");
    printf("ID: %d, Name: %s\n", s.id, s.name);
    printf("DOB: %d/%d/%d\n", s.dob.day, s.dob.month, s.dob.year);
    printf("Address: %d %s, %s %s\n", s.address.houseNo, s.address.street, 
                                     s.address.city, s.address.postalCode);
    printf("Courses:\n");
    for(int i = 0; i < 5; i++) {
        printf("  %s - %s (%d credits) Grade: %c\n", 
               s.courses[i].code, s.courses[i].name, 
               s.courses[i].creditHours, s.courses[i].grade);
    }
    printf("CGPA: %.2f\n", s.cgpa);
}

int main() {
    struct Student students[100];
    int count = 0;
    int choice;
    
    // Initialize all CGPAs to 0
    for(int i = 0; i < 100; i++) {
        students[i].cgpa = 0.0;
    }
    
    do {
        printf("\n=== Student Management System ===\n");
        printf("1. Add Student\n2. Update CGPA\n3. Search by ID\n");
        printf("4. Display High CGPA Students\n5. Find Oldest/Youngest\n");
        printf("6. Display All\n0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: 
                if (count < 100) {
                    addStudent(students, &count);
                } else {
                    printf("Database full! Cannot add more students.\n");
                }
                break;
            case 2:
                if (count > 0) {
                    updateAllCGPA(students, count);
                    printf("CGPA updated for all students.\n");
                } else {
                    printf("No students in database!\n");
                }
                break;
            case 3:
                if (count > 0) {
                    int id;
                    printf("Enter ID to search: ");
                    scanf("%d", &id);
                    searchByID(students, count, id);
                } else {
                    printf("No students in database!\n");
                }
                break;
            case 4:
                if (count > 0) {
                    float threshold;
                    printf("Enter CGPA threshold: ");
                    scanf("%f", &threshold);
                    displayHighCGPA(students, count, threshold);
                } else {
                    printf("No students in database!\n");
                }
                break;
            case 5:
                findOldestYoungest(students, count);
                break;
            case 6:
                if (count > 0) {
                    for(int i = 0; i < count; i++) {
                        printf("\n=== Student %d ===\n", i+1);
                        displayStudent(students[i]);
                    }
                } else {
                    printf("No students in database!\n");
                }
                break;
            case 0:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while(choice != 0);
    
    return 0;
}