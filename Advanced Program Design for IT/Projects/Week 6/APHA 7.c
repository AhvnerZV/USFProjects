/*
 * AHPA #7: The USF Students
 *
 * The university has decided that they need to do a better job of
 * keeping track of all of the information that they have about USF 
 * students.
 *
 * They want you to create a C program that will allow them to enter a 
 * student's name, age, U number, grade point average, if they live on 
 * campus (yes/no), and if they have paid for the current semester (yes/
 * no).
 *
 * You need to create a structure that will contain this information.
 * Once you have created it, enter data into a structure variable for one 
 * student.
 *
 * Then copy that student's data to another structure variable and switch 
 * the answers for where they live and if they have paid for the current 
 * semester.
 *
 * Print out the current data for both students.

 *
 * Student Name:  Ahvner Vazquez
 */

#include <stdio.h>
#include <string.h>

struct Student {
    char name[100];
    int age;
    char uNumber[20];
    float gpa;
    char livesOnCampus[4]; // "yes" or "no"
    char hasPaid[4];       // "yes" or "no"
};

void printStudent(struct Student s, int num, int switched) {
    if (switched == 0) {
        printf("--- Student %d Information ---\n", num);
    } else {
        printf("--- Student %d Information (After Switching) ---\n", num);
    }
    printf("Name: %s\n", s.name);
    printf("Age: %d\n", s.age);
    printf("U Number: %s\n", s.uNumber);
    printf("GPA: %.2f\n", s.gpa);

    // Convert yes/no to Yes/No
    if (strcmp(s.livesOnCampus, "yes") == 0) {
        printf("Lives on Campus: Yes\n");
    } else {
        printf("Lives on Campus: No\n");
    }

    if (strcmp(s.hasPaid, "yes") == 0) {
        printf("Has Paid: Yes\n");
    } else {
        printf("Has Paid: No\n");
    }
}

int main(void) {
    struct Student student1, student2;

    // Read input
    fgets(student1.name, sizeof(student1.name), stdin);
    // Remove trailing newline from name
    size_t len = strlen(student1.name);
    if (len > 0 && student1.name[len - 1] == '\n') {
        student1.name[len - 1] = '\0';
    }

    scanf("%d", &student1.age);
    scanf("%s", student1.uNumber);
    scanf("%f", &student1.gpa);
    scanf("%s", student1.livesOnCampus);
    scanf("%s", student1.hasPaid);

    // Copy student1 to student2
    student2 = student1;

    // Switch livesOnCampus and hasPaid
    if (strcmp(student2.livesOnCampus, "yes") == 0) {
        strcpy(student2.livesOnCampus, "no");
    } else {
        strcpy(student2.livesOnCampus, "yes");
    }

    if (strcmp(student2.hasPaid, "yes") == 0) {
        strcpy(student2.hasPaid, "no");
    } else {
        strcpy(student2.hasPaid, "yes");
    }

    // Print both students
    printStudent(student1, 1, 0);
    printf("\n"); // Blank line
    printStudent(student2, 2, 1);

    return 0;
}
