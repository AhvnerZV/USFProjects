#include <stdio.h>

/*
    You are going to create a C array to store final exam scores for 5 students (90, 82, 65, 79, 67).
    Later, two additional students join the class and you need to add their scores (81, 72).
    Finally, you need to look for any D (60-69) scores and boost them to C(70) scores.
    You will use pointer arithmetic to manipulate the array.

    REMEMBER to answer the questions below!!
*/

/*
    Question 1: Assuming the you had sized the finalExams array based on your class size (5), 
    what just happened when you added the scores for the two additional students to your array? 
    What would this mean in terms of programming security?

    Your Answer: 
    Writing beyond a 5-element array would overrun the buffer (buffer overflow). That’s undefined
    behavior and a serious memory-safety vulnerability that can corrupt adjacent memory, crash the
    program, or be exploited to alter control flow or inject code.
*/

/*
    Question 2: If you executed the code: testPtr = startPtr - endPtr and then tried to store 
    the value "5" in location testPtr, what would happen?

    Your Answer: 
    (startPtr - endPtr) produces a ptrdiff_t (an integer distance), not a valid address. Assigning
    that integer to a pointer and writing through it is undefined behavior (likely a crash or memory
    corruption).
*/

int main(void)
{
    // Step 0: Create and initialize the array and pointers
    int finalExams[10] = {0};
    int *startPtr = finalExams;      // first valid element
    int *endPtr   = finalExams;      // one past the last valid element (initially none)
    int *testPtr;                    // described in Q2; unused in code

    // Step 1: Print the entire array (locations 0-9)
    printf("Print entire array before modification (locations 0-9):\n");
    for (int *p = startPtr; p < startPtr + 10; ++p) {
        printf("%d%s", *p, (p < startPtr + 9) ? " " : "\n");
    }

    // Step 2: Load the first 5 scores: 90, 82, 65, 79, 67
    int given5[5] = {90, 82, 65, 79, 67};
    printf("Load the contents of the finalExams array...\n");
    for (int *g = given5; g < given5 + 5; ++g) {
        *endPtr = *g;    // write via pointer
        ++endPtr;        // extend valid range
    }
    // Print the entire array after loading the first 5 (locations 0-9)
    printf("Print entire updated array (locations 0-9):\n");
    for (int *p = startPtr; p < startPtr + 10; ++p) {
        printf("%d%s", *p, (p < startPtr + 9) ? " " : "\n");
    }

    // Step 3: Two new students join: add 81, 72
    int given2[2] = {81, 72};
    printf("Adding new scores to the array...\n");
    for (int *g = given2; g < given2 + 2; ++g) {
        *endPtr = *g;    // append using pointers
        ++endPtr;        // advance endPtr to maintain valid range
    }
    // Print the entire array (locations 0-9) again
    printf("Print entire array (locations 0-9):\n");
    for (int *p = startPtr; p < startPtr + 10; ++p) {
        printf("%d%s", *p, (p < startPtr + 9) ? " " : "\n");
    }

    // Step 4: Look for D (60-69) scores and boost them to C(70) scores
    for (int *p = startPtr; p < endPtr; ++p) {
        if (*p >= 60 && *p <= 69) {
            *p = 70;
        }
    }
    // Print the entire array (locations 0-9) again
    printf("Print entire array after boosting D scores to C (locations 0-9):\n");
    for (int *p = startPtr; p < startPtr + 10; ++p) {
        printf("%d%s", *p, (p < startPtr + 9) ? " " : "\n");
    }

    (void)testPtr; // silence unused warning, retained per instructions
    return 0;
}
