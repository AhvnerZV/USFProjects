#include <stdio.h>

typedef struct {
    int seat;
    char name;
    double score; // names the fields in the array. Struct is first, name is second, score is last
} Student; // tells the compiler we are defining a new data type called Student

int main(void) {
    const int numStudents = 9; // defines a constant for the number of students which is used to size the array and the for loop

    Student s[9] = { // creates an array of 9 Students
        {1,'B',79.54}, {2,'M',82.13}, {3,'T',74.61},
        {4,'J',91.12}, {5,'P',78.83}, {6,'E',97.17},
        {7,'H',85.65}, {8,'R',65.42}, {9,'X',70.26}
    };

    printf("Number of students: %d\n", numStudents); // prints the number of students

    for(int i = 0; i < numStudents; i++) { // the i++ increments i by one each time it runs the loop which allows it to run 9 times (numStendent)
        printf("%d, %c, %.2f\n", s[i].seat, s[i].name, s[i].score); // prints the seat, name and score of each student in the array

        if((i + 1 ) % 3 == 0) { // checks if the current student is the third in the row. the % operator checks if the number is a multiple of 3
            printf("\n"); // prints a new line after every third student
        }

    }

    return 0;
}
