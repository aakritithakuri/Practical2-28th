#include <stdio.h>

int main()
{
    char firstWord[20];
    char secondWord[20];
    int  num;

    // Prompt the user //
    printf("Enter two words and an integer from keyboard:\n");
    // read two words and an integer. For the words, read only 19 chars (leave room for \0 which represents the end of the string
   
     scanf("%19s %19s %d", firstWord, secondWord, &num);  
 
    // display two words and an integer 
    printf("%s %s \n%d \n", firstWord, secondWord, num);  
   // prevent a buffer overflow if the user types a very long word.
   
    if (scanf("%19s %19s %d", firstWord, secondWord, &num) != 3) {
    fprintf(stderr, "Error: please enter two words (max 19 chars each) and an integer.\n");
    return 1;
}
 
    return 0; 
} 

