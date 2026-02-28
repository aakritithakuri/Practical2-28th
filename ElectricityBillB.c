/*
 * ElectricityBillB.c
 * Practical 3, Step 6
 *
 * Extends ElectricityBillA.c to process multiple customers using a for loop.
 * Validates all input per customer, accumulates total units, and prints
 * a summary at the end.
 *
 * @author Aakriti Thakuri
 */

#include <stdio.h>

#define MAX_CUSTOMERS 10
#define MAX_METRE     9999
#define MAX_UNITS     1000

/* Returns the maximum valid day for a given month (1-12).
 * February is capped at 29 (most permissive; year not provided). */
static int daysInMonth(int month)
{
    switch (month) {
        case 1: case 3: case 5: case 7:
        case 8: case 10: case 12: return 31;
        case 4: case 6: case 9: case 11: return 30;
        case 2:                          return 29;
        default:                         return -1;
    }
}

/* Flush leftover characters up to the next newline */
static void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}

/*
 * Validate one customer's data.
 * Returns 1 if all data is valid, 0 if any error was found.
 * All errors are reported before returning.
 */
static int validateCustomer(int prev, int curr, int day, int month)
{
    int valid = 1;

    if (prev < 0 || prev > MAX_METRE) {
        printf("  Error: previous meter reading out of range (0-%d)\n", MAX_METRE);
        valid = 0;
    }
    if (curr < 0 || curr > MAX_METRE) {
        printf("  Error: current meter reading out of range (0-%d)\n", MAX_METRE);
        valid = 0;
    }
    if (prev > curr) {
        printf("  Error: previous reading is more than present reading\n");
        valid = 0;
    }
    if ((curr - prev) > MAX_UNITS) {
        printf("  Error: electricity used exceeds %d units\n", MAX_UNITS);
        valid = 0;
    }
    if (month < 1 || month > 12) {
        printf("  Error: month out of range (1-12)\n");
        valid = 0;
    } else {
        int maxDay = daysInMonth(month);
        if (day < 1 || day > maxDay) {
            printf("  Error: day %d is invalid for month %d (max %d)\n",
                   day, month, maxDay);
            valid = 0;
        }
    }

    return valid;
}

int main(void)
{
    int numCustomers;
    int totalUnits    = 0;
    int validCount    = 0;
    int invalidCount  = 0;

    /* Ask how many customers to process */
    printf("How many customers to process (1-%d)? ", MAX_CUSTOMERS);
    if (scanf("%d", &numCustomers) != 1 ||
        numCustomers < 1 || numCustomers > MAX_CUSTOMERS) {
        fprintf(stderr,
                "Error: Please enter a number between 1 and %d.\n",
                MAX_CUSTOMERS);
        return 1;
    }

    /* Process each customer in turn */
    for (int c = 1; c <= numCustomers; c++) {
        int prev, curr, day, month;

        printf("\n--- Customer %d of %d ---\n", c, numCustomers);
        printf("Enter: previous reading, current reading, day, month: ");

        /* Validate that four integers were entered */
        if (scanf("%d %d %d %d", &prev, &curr, &day, &month) != 4) {
            printf("  Error: Invalid input — please enter four integers.\n");
            clearInputBuffer();
            invalidCount++;
            continue;  /* skip to next customer */
        }

        /* Echo the input */
        printf("  Input received: %d %d %d %d\n", prev, curr, day, month);

        /* Validate the data */
        if (validateCustomer(prev, curr, day, month)) {
            int units = curr - prev;
            totalUnits += units;
            validCount++;
            printf("  Units used: %d  [OK]\n", units);
        } else {
            invalidCount++;
        }
    }

    // Summary 
    printf("\n========== SUMMARY ==========\n");
    printf("Customers processed : %d\n", numCustomers);
    printf("Valid records       : %d\n", validCount);
    printf("Invalid records     : %d\n", invalidCount);
    printf("Total units used    : %d\n", totalUnits);
    printf("==============================\n");

    return 0;
}
