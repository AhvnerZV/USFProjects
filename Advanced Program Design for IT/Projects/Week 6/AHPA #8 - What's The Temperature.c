/*
 * AHPA #8: Temperatures
 *
 * Create a program that will allow a user to enter a temperature.  
 * They can then ask for the temperature to be converted to either 
 * Celsius or Fahrenheit.
 * Print out the resulting temperature.
 *
 * Create a function to convert an entered temperature to Celsius and
 * create a different function to convert an entered temperature to
 * Fahrenheit.
 *
 * Student Name: Ahvner Vazquez
 *
 */

/* Ask what temp to convert depending on user input
 *calculate the conversion after they choose what to convert to assuming they convert to the other tempeture type
 * Print out the resulting temperature
 */


/*
 * AHPA #8: Temperature Conversion
 *
 * This program converts a temperature value
 * to either Celsius or Fahrenheit using functions.
 */

#include <stdio.h>

// Convert Fahrenheit to Celsius
double toCelsius(double fahrenheit) {
    return (fahrenheit - 32.0) * 5.0 / 9.0;
}

// Convert Celsius to Fahrenheit
double toFahrenheit(double celsius) {
    return (celsius * 9.0 / 5.0) + 32.0;
}

int main(void) {
    double value;
    char unit;

    // Friendly prompts for the user
    printf("Welcome to the Temperature Converter!\n");
    printf("====================================\n");
    printf("Enter a temperature value: ");
    scanf("%lf", &value);

    printf("Enter conversion type (C for Celsius, F for Fahrenheit): ");
    scanf(" %c", &unit);  // note the space before %c to skip newline

    printf("\n");

    if (unit == 'C' || unit == 'c') {
        double result = toCelsius(value);
        printf("%.2f Fahrenheit is %.2f Celsius\n", value, result);
    } else if (unit == 'F' || unit == 'f') {
        double result = toFahrenheit(value);
        printf("%.2f Celsius is %.2f Fahrenheit\n", value, result);
    } else {
        printf("Invalid option! Please enter 'C' or 'F'.\n");
    }

    printf("\nThank you for using the Temperature Converter!\n");

    return 0;
}
