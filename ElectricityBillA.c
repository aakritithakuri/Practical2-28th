/* Electricity bill 
Practical 2, Part 2 
 
@author Aakriti Thakuri */ 
                                                                
#include <stdio.h>

/* Returns the number of days in a given month (1-12).
 * February is treated as having 29 days (most permissive for validation). */
static int daysInMonth(int month)
{
    switch (month) {
        case 1: case 3: case 5: case 7:
        case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return 29; /* allow up to 29 for Feb */
        default:
            return -1; /* invalid month */
    }
}

int main(void)
{
    int previousMetre, currentMetre, day, month;
    int errorFound = 0; /* tracks whether any error was reported */

    /* Prompt user */
    printf("Enter previous metre reading, current metre reading, day and month\n");
    printf("(separated by spaces): ");

    /* Defensive programming: validate scanf read all 4 integers successfully */
    if (scanf("%d %d %d %d", &previousMetre, &currentMetre, &day, &month) != 4) {
        fprintf(stderr, "Error: Invalid input format — please enter four integers.\n");
        return 1;
    }

    /* Display the input data back to the user */
    printf("%d %d %d %d\n", previousMetre, currentMetre, day, month);

    /* ------------------------------------------------------------------ */
    /* Validation                                                           */
    /* ------------------------------------------------------------------ */

    /* (i) Current metre reading within range 0–9999 */
    if (currentMetre < 0 || currentMetre > 9999) {
        printf("Error: current meter reading out of range\n");
        errorFound = 1;
    }

    /* (i) Previous metre reading within range 0–9999 */
    if (previousMetre < 0 || previousMetre > 9999) {
        printf("Error: previous meter reading out of range\n");
        errorFound = 1;
    }

    /* (ii) Previous must not be greater than present */
    if (previousMetre > currentMetre) {
        printf("Error: previous reading is more than present reading\n");
        errorFound = 1;
    }

    /* (iii) Electricity used must not exceed 1000 units */
    if ((currentMetre - previousMetre) > 1000) {
        printf("Error: electricity used exceeds 1000 units\n");
        errorFound = 1;
    }

    /* (iv) Month must be in range 1–12 */
    if (month < 1 || month > 12) {
        printf("Error: month out of range (must be 1–12)\n");
        errorFound = 1;
    } else {
        /* (iv) Day must be valid for the given month */
        int maxDay = daysInMonth(month);

        if (day < 1 || day > maxDay) {
            /* Provide a specific message per month group */
            if (month == 1 || month == 3 || month == 5 || month == 7 ||
                month == 8 || month == 10 || month == 12) {
                printf("Error: invalid day for a 31-day month\n");
            } else if (month == 4 || month == 6 ||
                       month == 9 || month == 11) {
                printf("Error: invalid day for a 30-day month\n");
            } else { /* February */
                printf("Error: invalid day for February (max 29)\n");
            }
            errorFound = 1;
        }
    }

    /* Summary */
    if (!errorFound) {
        printf("All input values are valid.\n");
    }

    return 0;
}