#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_EMPLOYEES 50
#define MAX_SUBORDINATES 10

struct Employee {
    int id;
    char name[50];
    char designation[50];
    float salary;
    struct Employee *manager;
    struct Employee *subordinates[MAX_SUBORDINATES];
    int subCount;
};

struct Department {
    char name[50];
    struct Employee *employees[MAX_EMPLOYEES];
    int empCount;
    struct Employee *head;
};

static int nextId = 1;

struct Employee* createEmployee(char name[], char designation[], float salary) {
    struct Employee *emp = (struct Employee*)malloc(sizeof(struct Employee));
    emp->id = nextId++;
    strcpy(emp->name, name);
    strcpy(emp->designation, designation);
    emp->salary = salary;
    emp->manager = NULL;
    emp->subCount = 0;
    return emp;
}

void addSubordinate(struct Employee *manager, struct Employee *subordinate) {
    if (manager->subCount < MAX_SUBORDINATES) {
        manager->subordinates[manager->subCount++] = subordinate;
        subordinate->manager = manager;
    }
}

float totalSalaryExpense(struct Employee *emp) {
    float total = emp->salary;
    for (int i = 0; i < emp->subCount; i++) {
        total += totalSalaryExpense(emp->subordinates[i]);
    }
    return total;
}

void reportingChain(struct Employee *emp) {
    if (emp == NULL) return;
    reportingChain(emp->manager);
    printf("%s (%s) -> ", emp->name, emp->designation);
}

int countLevels(struct Employee *emp) {
    if (emp == NULL) return 0;
    
    int maxDepth = 0;
    for (int i = 0; i < emp->subCount; i++) {
        int depth = countLevels(emp->subordinates[i]);
        if (depth > maxDepth) maxDepth = depth;
    }
    return maxDepth + 1;
}

void displaySubordinates(struct Employee *manager, int level) {
    for (int i = 0; i < level; i++) printf("  ");
    printf("%s (%s)\n", manager->name, manager->designation);
    
    for (int i = 0; i < manager->subCount; i++) {
        displaySubordinates(manager->subordinates[i], level + 1);
    }
}

int main() {
    struct Employee *ceo = createEmployee("John CEO", "CEO", 100000);
    struct Employee *vp1 = createEmployee("Alice VP", "VP Technology", 80000);
    struct Employee *vp2 = createEmployee("Bob VP", "VP Sales", 75000);
    struct Employee *mgr1 = createEmployee("Carol Manager", "Development Manager", 60000);
    struct Employee *mgr2 = createEmployee("David Manager", "Sales Manager", 55000);
    struct Employee *emp1 = createEmployee("Eve Developer", "Senior Developer", 50000);
    struct Employee *emp2 = createEmployee("Frank Sales", "Sales Executive", 40000);
    
    addSubordinate(ceo, vp1);
    addSubordinate(ceo, vp2);
    addSubordinate(vp1, mgr1);
    addSubordinate(vp2, mgr2);
    addSubordinate(mgr1, emp1);
    addSubordinate(mgr2, emp2);
    
    printf("Total salary expense under CEO: $%.2f\n", totalSalaryExpense(ceo));
    
    printf("\nReporting chain for Eve Developer:\n");
    reportingChain(emp1);
    printf("END\n");
    
    printf("\nOrganization levels: %d\n", countLevels(ceo));
    
    printf("\nAll employees under VP Technology:\n");
    displaySubordinates(vp1, 0);
    
    return 0;
}