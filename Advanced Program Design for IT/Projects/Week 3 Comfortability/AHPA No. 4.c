/*
 * AHPA #8: The C ATM Machine
 *
 * Two people, "a" and "b", have checking and savings accounts. 
 *
 * Create a 2x2 array to hold their amounts: a ‚Äì checking: $500, savings: 
 * $1,000; b ‚Äì checking: $750, savings: $325.
 *
 * Have the ATM machine ask the user their name.
 *
 * Ask the user if they want to withdraw from their checking or their 
 * savings account.
 *
 * Use a switch statement to process different types of accounts.
 *
 * Create software that will provide an ATM user with the  proper change 
 * for any dollar amount up to $200.
 *
 * Example: Run the code for $19, $55, and $200.
 *
 * Student Name: Ahvner Vazquez 
 */


#include <stdio.h>   // Needed for input/output functions (printf, scanf)
#include <string.h>  // Provides string utilities (not heavily used here)
#include <ctype.h>   // Provides tolower() for handling uppercase/lowercase safely

int main(void) {
    // -------------------------------------------------------------------
    // STEP 1: Initialize balances
    //
    // 2D array: balances[person][account]
    //   person: 0 = "a", 1 = "b"
    //   account: 0 = checking, 1 = savings
    // Each cell stores the balance for that person and account.
    // -------------------------------------------------------------------
    int balances[2][2] = { {500, 1000}, {750, 325} };

    // Buffers for user input: name and account choice
    char name[16];
    char acct[16];
    int amount; // withdrawal amount

    // -------------------------------------------------------------------
    // STEP 2: Ask for user input (must match lecture format exactly!)
    // Prompts are printed with printf; user enters responses with scanf.
    // -------------------------------------------------------------------

    // Ask for name ("a" or "b")
    printf("Enter your name:\n");
    if (scanf("%15s", name) != 1) return 1; // Protect against invalid input

    // Ask which account to withdraw from (checking or savings)
    printf("Would you like to withdraw from (c)hecking or (s)avings?\n");
    if (scanf("%15s", acct) != 1) return 1;

    // Ask how much to withdraw (must be ≤ 200)
    printf("How much would you like to withdraw?\n");
    if (scanf("%d", &amount) != 1) return 1;

    // -------------------------------------------------------------------
    // STEP 3: Map user input to indices in balances[][]
    // -------------------------------------------------------------------

    // Determine which person ("a" → 0, "b" → 1)
    int person = -1;
    char n0 = (char)tolower((unsigned char)name[0]); // Take first char, lowercase it
    if (n0 == 'a') person = 0;
    else if (n0 == 'b') person = 1;
    else return 1; // Invalid name

    // Determine which account ("c" → checking, "s" → savings)
    int account = -1;
    char a0 = (char)tolower((unsigned char)acct[0]); // First char of account choice
    if (a0 == 'c') account = 0;
    else if (a0 == 's') account = 1;
    else return 1; // Invalid account choice

    // -------------------------------------------------------------------
    // STEP 4: Validate withdrawal constraints
    // Amount must be > 0, ≤ 200, and ≤ account balance.
    // -------------------------------------------------------------------
    if (amount <= 0 || amount > 200) return 1;
    if (amount > balances[person][account]) return 1;

    // -------------------------------------------------------------------
    // STEP 5: Print the withdrawal amount
    // Matches lecture format exactly.
    // -------------------------------------------------------------------
    printf("Amount in account to be withdrawn from: $%d\n", amount);

    // -------------------------------------------------------------------
    // STEP 6: Dispense bills
    // Greedy algorithm: take as many of the largest bills as possible.
    // Bills are processed in order: 100, 50, 20, 10, 5, 1.
    // For each bill used, print one line in the format: "$   100 bill"
    // (Dollar sign, 3 spaces, denomination, space, word "bill").
    // -------------------------------------------------------------------
    int bills[6] = {100, 50, 20, 10, 5, 1};
    int remaining = amount;
    for (int i = 0; i < 6; ++i) {
        int count = remaining / bills[i]; // how many of this bill fit
        remaining %= bills[i];            // subtract those from remaining
        for (int k = 0; k < count; ++k) {
            printf("$   %d bill\n", bills[i]);
        }
    }

    // -------------------------------------------------------------------
    // STEP 7: Deduct withdrawal and print final balance
    // Must match lecture format exactly.
    // -------------------------------------------------------------------
    balances[person][account] -= amount;
    printf("Amount in account after withdrawal: $%d\n", balances[person][account]);

    return 0; // Program ends successfully
}
