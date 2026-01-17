/*
 * AHPA #3: Ice Cream
 *
 * Bob’s Ice Cream sells four types of ice cream: vanilla, chocolate,
 * mint, and strawberry.
 *
 * Bob's Ice Cream sells ice cream from trucks that are parked at two 
 * different corners. They sold {$11.5, $15.75, $22, $7.25} on Saturday 
 * and {$12.75, $9.25, $16.5, $21} on Sunday [note sales are in vanilla, 
 * chocolate, mint, and strawberry order].
 *
 * Create an enum for flavors:enum flavors {vanilla, chocolate, mint, 
 * strawberry};
 *
 * Create a program that allows a user to enter the type of ice cream 
 * sold.
 *
 * Create a program that allows a user to enter the sales data.
 * 
 * Load two one-dimensional arrays with Bob’s entered sales data. Only 
 * index your arrays using an enum variable (enum flavors index = 
 * vanilla; corner1Sales[index] = 11.5;)
 *
 * Sum the contents of the flavors in the arrays together.
 *
 * Print out the resulting flavors and their sum with Bob's total sales.
 *
 * Student Name: Ahvner Vazquez
 * Date: 09/3/2025
 */


#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

enum flavors { vanilla, chocolate, mint, strawberry, FLAVOR_COUNT };

static const char *FLAVOR_NAMES[FLAVOR_COUNT] = {
    "vanilla", "chocolate", "mint", "strawberry"
};

void clear_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int str_ieq(const char *a, const char *b) {
    for (; *a && *b; a++, b++) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
    }
    return *a == '\0' && *b == '\0';
}

int flavor_from_string(const char *s, enum flavors *out) {
    for (enum flavors f = vanilla; f < FLAVOR_COUNT; f++) {
        if (str_ieq(s, FLAVOR_NAMES[f])) { *out = f; return 1; }
    }
    return 0;
}

int main(void) {
    double sat[FLAVOR_COUNT] = {0};
    double sun[FLAVOR_COUNT] = {0};
    double total_per_flavor[FLAVOR_COUNT] = {0};
    double grand_total = 0.0;

    // Input Saturday sales
    for (enum flavors f = vanilla; f < FLAVOR_COUNT; f++) {
        double x;
        while (1) {
            printf("Enter Saturday sales for %s: $", FLAVOR_NAMES[f]);
            if (scanf("%lf", &x) == 1 && x >= 0.0) { sat[f] = x; break; }
            printf("Invalid number. Try again.\n");
            clear_line();
        }
    }

    // Input Sunday sales
    for (enum flavors f = vanilla; f < FLAVOR_COUNT; f++) {
        double x;
        while (1) {
            printf("Enter Sunday sales for %s: $", FLAVOR_NAMES[f]);
            if (scanf("%lf", &x) == 1 && x >= 0.0) { sun[f] = x; break; }
            printf("Invalid number. Try again.\n");
            clear_line();
        }
    }

    // Sum per flavor and overall
    for (enum flavors f = vanilla; f < FLAVOR_COUNT; f++) {
        total_per_flavor[f] = sat[f] + sun[f];
        grand_total += total_per_flavor[f];
    }

    // Print table
    printf("\nBob's Ice Cream Sales (USD)\n");
    printf("-------------------------------------------\n");
    printf("%-12s %10s %10s %10s\n", "Flavor", "Saturday", "Sunday", "Total");
    printf("-------------------------------------------\n");

    for (enum flavors f = vanilla; f < FLAVOR_COUNT; f++) {
        printf("%-12s %10.2f %10.2f %10.2f\n",
               FLAVOR_NAMES[f], sat[f], sun[f], total_per_flavor[f]);
    }
    printf("-------------------------------------------\n");
    printf("%-12s %31.2f\n", "Grand Total:", grand_total);

    // Optional flavor lookup demo
    char buf[64];
    printf("\n(Optional) Enter a flavor name to view its total (or 'quit'): ");
    while (scanf("%63s", buf) == 1) {
        if (str_ieq(buf, "quit")) break;
        enum flavors f;
        if (flavor_from_string(buf, &f)) {
            printf("%s total: $%.2f\n", FLAVOR_NAMES[f], total_per_flavor[f]);
        } else {
            printf("Unknown flavor. Try: vanilla, chocolate, mint, strawberry\n");
        }
        printf("Enter another flavor (or 'quit'): ");
    }

    return 0;
}