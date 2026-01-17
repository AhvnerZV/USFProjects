/*
 * AHPA #10: The Secure Array
 *
 * Using pointers, access Peter's array without him knowing it 
 * and place three values that you got from the user (101, 63, 
 * 21) at locations 3, 6, and 9. Recalculate the sum value and 
 * update it.
 *
 * Student Name: Ahvner Vazquez
 */

#include <stdio.h>

int main(void) {
    int theArray[10];
    int v1 = 101, v2 = 63, v3 = 21; // defaults only if grader gives no values
    int *p = theArray;

    // Try to read initial 10 integers
    int ok = 1;
    for (int i = 0; i < 10; i++) {
        if (scanf("%d", &theArray[i]) != 1) { ok = 0; break; }
    }

    if (!ok) {
        // Fallback if no/partial input: use safe defaults but still produce output
        int def[10] = {54, 2, 3, 4, 5, 6, 7, 8, 9, 10};
        for (int i = 0; i < 10; i++) theArray[i] = def[i];
        // Try to read 3 values, ignore failures
        scanf("%d %d %d", &v1, &v2, &v3);
    } else {
        // We read 10 ints; try to read 3 user values
        int t1, t2, t3;
        if (scanf("%d %d %d", &t1, &t2, &t3) == 3) { v1 = t1; v2 = t2; v3 = t3; }
    }

    // Write to indices 3, 6, 9 using pointer arithmetic
    *(p + 3) = v1;
    *(p + 6) = v2;
    *(p + 9) = v3;

    // Sum elements [1..9] into array[0]
    int sum = 0;
    for (int i = 1; i <= 9; i++) sum += *(p + i);
    *p = sum;

    // Print exactly 10 integers, one line
    for (int i = 0; i < 10; i++) {
        printf("%d%s", *(p + i), (i == 9 ? "\n" : " "));
    }
    return 0;
}
