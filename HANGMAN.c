#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WRONG 6      /* maximum wrong guesses allowed */
#define WORD_COUNT 15    /* number of words in the list   */

/* ---------- Function declarations ---------- */
int  pickWord(int total);
void initDisplay(char display[], int length);
int  checkGuess(char *secret, char display[], char guess);
int  alreadyGuessed(char used[], int usedCount, char guess);
void drawHangman(int wrong);
void showStatus(char *hint, char display[], char used[], int usedCount, int wrong);

int main()
{
    /*
     * Default list: every row has { "word", "hint line" }
     * Column 0 = secret word, Column 1 = its hint.
     * To add a new word, add a new row and increase WORD_COUNT.
     */
    char *list[WORD_COUNT][2] = {
        { "computer", "An electronic machine that processes data" },
        { "program",  "A set of instructions written in a language like C" },
        { "keyboard", "You type on it to give input" },
        { "network",  "Many computers connected together to share data" },
        { "variable", "A named memory location whose value can change" },
        { "function", "A block of code that performs one task and can be called" },
        { "pointer",  "Stores the address of another variable" },
        { "library",  "A collection of ready-made functions, e.g. stdio.h" },
        { "compiler", "Converts source code into machine code" },
        { "software", "Programs and apps (opposite of hardware)" },
        { "array",    "Stores many values of the same type under one name" },
        { "loop",     "Repeats a block of code again and again" },
        { "string",   "A group of characters ending with a null character" },
        { "integer",  "A data type used to store whole numbers" },
        { "memory",   "Where a computer stores data and programs while running" }
    };

    char *secret;            /* pointer to the chosen word          */
    char *hint;              /* pointer to the hint of that word    */
    int  index;              /* row number chosen from the list     */
    char display[30];        /* what the player sees: _ _ a _ ...   */
    char used[26];           /* letters already guessed             */
    int  usedCount = 0;      /* how many letters guessed so far     */
    int  wrong = 0;          /* wrong guesses so far                */
    int  length;             /* length of secret word               */
    int  correctLetters = 0; /* how many letters revealed so far    */
    char guess;
    int  found;

    srand(time(NULL));       /* seed random number generator */

    index = pickWord(WORD_COUNT);
    secret = list[index][0];     /* word of that row */
    hint   = list[index][1];     /* hint of that row */
    length = strlen(secret);
    initDisplay(display, length);

    printf("=====================================\n");
    printf("         WELCOME TO HANGMAN          \n");
    printf("=====================================\n");
    printf("Guess the word one letter at a time.\n");
    printf("You can make only %d wrong guesses.\n", MAX_WRONG);

    /* Game loop: runs until word is guessed or chances are over */
    while (wrong < MAX_WRONG && correctLetters < length)
    {
        showStatus(hint, display, used, usedCount, wrong);

        printf("Enter a letter: ");
        scanf(" %c", &guess);
        guess = tolower(guess);

        /* Check that input is a letter */
        if (!isalpha(guess))
        {
            printf("Please enter an alphabet only!\n");
            continue;
        }

        /* Check if the letter was already tried */
        if (alreadyGuessed(used, usedCount, guess))
        {
            printf("You already guessed '%c'. Try another.\n", guess);
            continue;
        }

        /* Save this guess */
        used[usedCount] = guess;
        usedCount++;

        /* Check the guess in the secret word */
        found = checkGuess(secret, display, guess);

        if (found > 0)
        {
            printf("Good! '%c' appears %d time(s).\n", guess, found);
            correctLetters = correctLetters + found;
        }
        else
        {
            wrong++;
            printf("Sorry, '%c' is not in the word.\n", guess);
        }
    }

    /* Game over: show the result */
    printf("\n-------------------------------------\n");
    if (correctLetters == length)
    {
        printf("CONGRATULATIONS! YOU WON!\n");
    }
    else
    {
        drawHangman(wrong);
        printf("GAME OVER! YOU LOST!\n");
    }
    printf("The correct word was: %s\n", secret);
    printf("-------------------------------------\n");

    return 0;
}

/* Picks a random position in the list (0 to total-1) and returns it */
int pickWord(int total)
{
    return rand() % total;
}

/* Fills the display array with underscores */
void initDisplay(char display[], int length)
{
    int i;
    for (i = 0; i < length; i++)
    {
        display[i] = '_';
    }
    display[length] = '\0';       /* end of string */
}

/*
 * Looks for 'guess' in the secret word.
 * Reveals every matching position in display.
 * Returns how many times the letter was found.
 */
int checkGuess(char *secret, char display[], char guess)
{
    int i, count = 0;
    for (i = 0; secret[i] != '\0'; i++)
    {
        if (secret[i] == guess)
        {
            display[i] = guess;
            count++;
        }
    }
    return count;
}

/* Returns 1 if letter was already guessed, otherwise 0 */
int alreadyGuessed(char used[], int usedCount, char guess)
{
    int i;
    for (i = 0; i < usedCount; i++)
    {
        if (used[i] == guess)
            return 1;
    }
    return 0;
}

/* Draws the hangman according to number of wrong guesses */
void drawHangman(int wrong)
{
    printf("\n  +---+\n");
    printf("  |   |\n");

    /* head */
    if (wrong >= 1) printf("  O   |\n");
    else            printf("      |\n");

    /* body and arms */
    if (wrong == 2)      printf("  |   |\n");
    else if (wrong == 3) printf(" /|   |\n");
    else if (wrong >= 4) printf(" /|\\  |\n");
    else                 printf("      |\n");

    /* legs */
    if (wrong == 5)      printf(" /    |\n");
    else if (wrong >= 6) printf(" / \\  |\n");
    else                 printf("      |\n");

    printf("      |\n");
    printf("=========\n");
}

/* Shows the current state of the game */
void showStatus(char *hint, char display[], char used[], int usedCount, int wrong)
{
    int i;

    drawHangman(wrong);

    printf("\nHint : %s", hint);
    printf("\nWord : ");
    for (i = 0; display[i] != '\0'; i++)
    {
        printf("%c ", display[i]);
    }

    printf("\nLetters tried: ");
    for (i = 0; i < usedCount; i++)
    {
        printf("%c ", used[i]);
    }

    printf("\nWrong guesses: %d / %d", wrong, MAX_WRONG);
    printf("\nChances left : %d\n\n", MAX_WRONG - wrong);
}

