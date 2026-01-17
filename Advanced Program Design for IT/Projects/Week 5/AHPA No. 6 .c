/*
 * AHPA #6:Multiplication Table
 *
 * Write a program in C to display the 
 * multiplication table for numbers 1-12 in 
 * a square table.
 *
 * Create a number guessing game that sets 
 * a number and then allows the user to 
 * guess it. The number will be between 1 
 * and 10.
 *
 * To calculate a random number between 
 * 1-10 for the game use:
 * int guessAnswer = (rand() % 20) + 1;
 *                          // random number
 *
 * Student Name: Ahvner Vazquez
 */

#include <stdio.h>
#include <stdlib.h>   // for rand() and srand()
#include <time.h>     // for seeding random numbers

int main(void) {
    // -------------------------------
    // Part 1: Multiplication Table
    // -------------------------------
    printf("Multiplication Table:\n");

    // Outer loop for rows (1 through 12)
    for (int i = 1; i <= 12; i++) {
        // Inner loop for columns (1 through 12)
        for (int j = 1; j <= 12; j++) {
            // %4d ensures the numbers align in 4-character wide fields
            printf("%4d", i * j);
        }
        printf("\n");  // Move to the next row after finishing one line
    }

    // -------------------------------
    // Part 2: Number Guessing Game
    // -------------------------------
    // Seed random number generator with current time
    srand(time(NULL));

    // Generate random number between 1 and 10
    int guessAnswer = (rand() % 10) + 1;  

    int userGuess = 0; // variable to store the user's guess

    // Loop until the user guesses correctly
    while (userGuess != guessAnswer) {
        printf("\nEnter your guess (1 - 10):\n");
        scanf("%d", &userGuess);

        if (userGuess < guessAnswer) {
            printf("Too low!\n");
        } else if (userGuess > guessAnswer) {
            printf("Too high!\n");
        } else {
            printf("You guessed it!\n");
        }
    }

    return 0;
}
