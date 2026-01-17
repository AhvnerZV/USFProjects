/*
 * AHPA #5: Caesar's Cipher
 *
 * Program Requirements:
 * ---------------------
 * 1. Open the file "clearMessage.txt".
 * 2. Read the file character by character using fgetc().
 * 3. Apply Caesar Cipher (+3 shift) to alphabetic characters only.
 *    - Uppercase letters: 'A'..'Z'
 *    - Lowercase letters: 'a'..'z'
 *    - Wrap around after 'Z' or 'z'
 * 4. Leave non-alphabetic characters unchanged.
 * 5. Write the result into "secretMessage.txt".
 * 6. Close both input and output files to avoid issues.
 *
 * Student name: Ahvner Vazquez
 */

#include <stdio.h>   // For file I/O functions (fopen, fgetc, fputc, fclose, printf)
#include <ctype.h>   // For character classification functions (isalpha, isupper, islower)

int main(void) {
    FILE *inFile, *outFile;  // File pointers to handle input/output files
    int ch;                  // Variable to hold each character read (int is used because fgetc returns int)

    // ------------------------
    // Step 1: Open input file
    // ------------------------
    inFile = fopen("clearMessage.txt", "r");  // Open file in "read" mode
    if (inFile == NULL) {                     // If the file does not exist or cannot be opened
        printf("Error: could not open clearMessage.txt\n");
        return 1; // Exit program with error code
    }

    // -------------------------
    // Step 2: Open output file
    // -------------------------
    outFile = fopen("secretMessage.txt", "w");  // Open file in "write" mode
    if (outFile == NULL) {                      // If the file cannot be created or written to
        printf("Error: could not create secretMessage.txt\n");
        fclose(inFile); // Close input file to prevent memory leak
        return 1;       // Exit program with error code
    }

    // ------------------------------------------------------
    // Step 3: Read input file character by character
    // ------------------------------------------------------
    // fgetc() reads ONE character at a time and returns it as an int
    // When the end of file (EOF) is reached, fgetc() returns -1 (EOF)
    while ((ch = fgetc(inFile)) != EOF) {
        
        // ---------------------------------------------------
        // Step 4: Apply Caesar Cipher ONLY if character is a letter
        // ---------------------------------------------------
        if (isalpha(ch)) { // Check if character is alphabetic (A-Z or a-z)

            // Case 1: Uppercase letters (A-Z)
            if (isupper(ch)) {
                // Shift character by 3 positions forward
                // Example: 'A' -> 'D', 'X' -> 'A'
                ch = ((ch - 'A' + 3) % 26) + 'A';
            }
            // Case 2: Lowercase letters (a-z)
            else if (islower(ch)) {
                // Shift character by 3 positions forward
                // Example: 'a' -> 'd', 'x' -> 'a'
                ch = ((ch - 'a' + 3) % 26) + 'a';
            }
        }
        // ---------------------------------------------------
        // Step 5: Write character to output file
        // ---------------------------------------------------
        // fputc() writes ONE character at a time to a file
        fputc(ch, outFile);
    }

    // ------------------------
    // Step 6: Close both files
    // ------------------------
    fclose(inFile);   // Always close input file
    fclose(outFile);  // Always close output file

    // ------------------------
    // Step 7: Inform user
    // ------------------------
    printf("Encryption complete. Check secretMessage.txt\n");

    return 0; // Exit successfully
}
