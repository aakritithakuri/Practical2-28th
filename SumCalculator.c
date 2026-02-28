#include <stdio.h>
int main() {
    int number;
    int sum = 0;
    int count = 0;
    
    printf("=== Sum Calculator ===\n");
    printf("Enter positive numbers (negative to stop):\n");
    
    // TODO: Write a while loop that:
    // 1. Prompts for a number
    // 2. Checks if scanf succeeded (validates input)
    // 3. Checks if number is negative (stop condition)
    // 4. Adds to sum if positive
    // 5. Displays current sum
    
    // Sample structure:
    while (1) {  // infinite loop with break condition
        printf("Enter number: ");
        if (scanf("%d", &number) != 1) {
            printf("Invalid input!\n");
            // Clear input buffer
            while (getchar() != '\n');
            continue;
        }
        
        if (number < 0) {
            break;  // Stop when negative
        }
        
        sum += number;
        count++;
        printf("Current sum: %d\n", sum);
    }
    
    printf("\nFinal sum: %d\n", sum);
    printf("Total numbers entered: %d\n", count);
    
    return 0;
}
