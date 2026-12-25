#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* Function declarations */

void clearScreen();
void pauseScreen();
void readLine(char text[], int size);

void displayTitle();
void displayInstructions();
void displayMainMenu();

void getPlayerNames(char playerOne[], char playerTwo[]);
void getSecretWord(char word[], char hint[]);
void displayHangman(int wrongGuesses);
void displayHiddenWord(char hiddenWord[]);
void displayUsedLetters(int guessedLetters[]);

char getPlayerGuess(int guessedLetters[]);

void displayScoreboard(
    char playerOne[],
    char playerTwo[],
    int playerOneScore,
    int playerTwoScore,
    int totalGames
);

void playRound(
    char playerOne[],
    char playerTwo[],
    int *playerOneScore,
    int *playerTwoScore,
    int *totalGames
);

/* Main function */

int main()
{
    char playerOne[50];
    char playerTwo[50];

    int playerOneScore = 0;
    int playerTwoScore = 0;
    int totalGames = 0;

    char menuChoice[10];
    int exitGame = 0;

    clearScreen();
    displayTitle();

    printf("\nEnter the name of Player 1: ");
    readLine(playerOne, 50);

    while (strlen(playerOne) == 0)
    {
        printf("Name cannot be empty. Enter again: ");
        readLine(playerOne, 50);
    }

    printf("\nEnter the name of Player 2: ");
    readLine(playerTwo, 50);

    while (strlen(playerTwo) == 0)
    {
        printf("Name cannot be empty. Enter again: ");
        readLine(playerTwo, 50);
    }

    while (exitGame == 0)
    {
        clearScreen();

        displayTitle();
        displayMainMenu();

        printf("\nEnter your choice: ");
        readLine(menuChoice, 10);

        if (strcmp(menuChoice, "1") == 0)
        {
            playRound(
                playerOne,
                playerTwo,
                &playerOneScore,
                &playerTwoScore,
                &totalGames
            );
        }
        else if (strcmp(menuChoice, "2") == 0)
        {
            clearScreen();
            displayTitle();
            displayInstructions();
            pauseScreen();
        }
        else if (strcmp(menuChoice, "3") == 0)
        {
            clearScreen();
            displayTitle();

            displayScoreboard(
                playerOne,
                playerTwo,
                playerOneScore,
                playerTwoScore,
                totalGames
            );

            pauseScreen();
        }
        else if (strcmp(menuChoice, "4") == 0)
        {
            exitGame = 1;
        }
        else
        {
            printf("\nInvalid menu choice!");
            printf("\nPlease select 1, 2, 3 or 4.");
            pauseScreen();
        }
    }

    clearScreen();
    displayTitle();

    printf("\n              FINAL SCOREBOARD\n");

    displayScoreboard(
        playerOne,
        playerTwo,
        playerOneScore,
        playerTwoScore,
        totalGames
    );

    printf("\nThank you for playing Hangman!\n");
    printf("Game closed successfully.\n");

    return 0;
}

/* Clears the console screen */

void clearScreen()
{
    system("cls");
}

/* Pauses the program until Enter is pressed */

void pauseScreen()
{
    printf("\nPress Enter to continue...");
    getchar();
}

/* Reads a complete line from the keyboard */

void readLine(char text[], int size)
{
    int length;
    int c;

    if (fgets(text, size, stdin) == NULL)
    {
        text[0] = '\0';
        return;
    }

    length = strlen(text);

    if (length > 0 && text[length - 1] == '\n')
    {
        text[length - 1] = '\0';
    }
    else
    {
        while ((c = getchar()) != '\n' && c != EOF)
        {
            /* Clear extra input characters */
        }
    }
}

/* Displays the game title */

void displayTitle()
{
    printf("\n");
    printf("========================================\n");
    printf("             HANGMAN GAME\n");
    printf("========================================\n");
}

/* Displays the main menu */

void displayMainMenu()
{
    printf("\n--------------- MAIN MENU --------------\n");

    printf("\n1. Start New Game");
    printf("\n2. Instructions");
    printf("\n3. View Scoreboard");
    printf("\n4. Exit Game");

    printf("\n----------------------------------------\n");
}

/* Displays the game instructions */

void displayInstructions()
{
    printf("\n--------------- INSTRUCTIONS -----------\n");

    printf("\n1. This is a two-player Hangman game.");
    printf("\n2. Player 1 enters a secret word.");
    printf("\n3. Player 1 also enters a hint for the word.");
    printf("\n4. Player 2 tries to guess the secret word.");
    printf("\n5. Player 2 must enter only one letter at a time.");
    printf("\n6. Correct guesses reveal the hidden letters.");
    printf("\n7. Each wrong guess adds one body part.");
    printf("\n8. First Head, then Body, Right Hand,");
    printf("\n   Left Hand, Right Leg and finally Left Leg.");
    printf("\n9. Player 2 gets a maximum of six wrong guesses.");
    printf("\n10. Player 2 can use one hint during each round.");
    printf("\n11. Repeating a guessed letter is not allowed.");
    printf("\n12. Guess the complete word before all attempts are used.");

    printf("\n----------------------------------------\n");
}

/* Gets the names of both players */

void getPlayerNames(char playerOne[], char playerTwo[])
{
    printf("\nPlayer 1 name: ");
    readLine(playerOne, 50);

    printf("\nPlayer 2 name: ");
    readLine(playerTwo, 50);
}

/* Gets the secret word and its hint */

void getSecretWord(char word[], char hint[])
{
    int i;
    int validWord;
    int letterCount;

    validWord = 0;

    while (validWord == 0)
    {
        printf("\nPlayer 1, enter the secret word: ");
        readLine(word, 50);

        if (strlen(word) == 0)
        {
            printf("Word cannot be empty!\n");
            continue;
        }

        validWord = 1;
        letterCount = 0;

        for (i = 0; word[i] != '\0'; i++)
        {
            if ((word[i] >= 'A' && word[i] <= 'Z') ||
                (word[i] >= 'a' && word[i] <= 'z'))
            {
                letterCount++;
            }
            else if (word[i] != ' ')
            {
                validWord = 0;
                break;
            }
        }

        if (validWord == 1 && letterCount == 0)
        {
            printf("Word must contain at least one letter!\n");
            validWord = 0;
            continue;
        }

        if (validWord == 0)
        {
            printf("Please use alphabets and spaces only!\n");
        }
    }

    /* Convert the secret word into uppercase */

    for (i = 0; word[i] != '\0'; i++)
    {
        if (word[i] >= 'a' && word[i] <= 'z')
        {
            word[i] = word[i] - 32;
        }
    }

    printf("\nEnter a hint for Player 2: ");
    readLine(hint, 100);

    while (strlen(hint) == 0)
    {
        printf("Hint cannot be empty. Enter again: ");
        readLine(hint, 100);
    }
}

/* Displays Hangman step by step */


void displayHangman(int wrongGuesses)
{
    printf("\n");
    printf("----------- HANGMAN -----------\n");

    printf("       +---+\n");
    printf("       |   |\n");

    // 1. Head
    if (wrongGuesses >= 1)
        printf("       O   |\n");
    else
        printf("           |\n");

    // 2, 3 and 4. Body and Hands
    if (wrongGuesses >= 4)
        printf("      /|\\  |\n");
    else if (wrongGuesses >= 3)
        printf("       |\\  |\n");
    else if (wrongGuesses >= 2)
        printf("       |   |\n");
    else
        printf("           |\n");

    // Lower part of the torso (appears together with the body)
    if (wrongGuesses >= 2)
        printf("       |   |\n");
    else
        printf("           |\n");

    // 5 and 6. Legs
    if (wrongGuesses >= 6)
        printf("      / \\  |\n");
    else if (wrongGuesses >= 5)
        printf("      /    |\n");
    else
        printf("           |\n");

    printf("           |\n");
    printf("      =========\n");

    printf("\n-------------------------------\n");
}


/* Displays the hidden word */

void displayHiddenWord(char hiddenWord[])
{
    int i;

    printf("\nHidden Word: ");

    for (i = 0; hiddenWord[i] != '\0'; i++)
    {
        printf("%c ", hiddenWord[i]);
    }

    printf("\n");
}

/* Displays the letters already guessed */

void displayUsedLetters(int guessedLetters[])
{
    int i;
    int foundLetter;

    foundLetter = 0;

    printf("\nGuessed Letters: ");

    for (i = 0; i < 26; i++)
    {
        if (guessedLetters[i] == 1)
        {
            printf("%c ", 'A' + i);
            foundLetter = 1;
        }
    }

    if (foundLetter == 0)
    {
        printf("No letters guessed yet.");
    }

    printf("\n");
}

/* Gets and validates one letter from Player 2 */

char getPlayerGuess(int guessedLetters[])
{
    char input[50];
    char guess;

    while (1)
    {
        printf("\nEnter a letter or ? for hint: ");

        readLine(input, 50);

        if (strlen(input) == 0)
        {
            printf("Input cannot be empty!\n");
            continue;
        }

        if (strcmp(input, "?") == 0)
        {
            return '?';
        }

        if (strlen(input) != 1)
        {
            printf("Please enter only one letter!\n");
            continue;
        }

        guess = input[0];

        if (!((guess >= 'A' && guess <= 'Z') ||
              (guess >= 'a' && guess <= 'z')))
        {
            printf("Invalid input! Enter an alphabet.\n");
            continue;
        }

        if (guess >= 'a' && guess <= 'z')
        {
            guess = guess - 32;
        }

        if (guessedLetters[guess - 'A'] == 1)
        {
            printf("You already guessed this letter!\n");
            continue;
        }

        return guess;
    }
}

/* Displays the scoreboard */

void displayScoreboard(
    char playerOne[],
    char playerTwo[],
    int playerOneScore,
    int playerTwoScore,
    int totalGames
)
{
    printf("\n========================================\n");
    printf("               SCOREBOARD\n");
    printf("========================================\n");

    printf("\nPlayer 1: %s", playerOne);
    printf("\nScore: %d", playerOneScore);

    printf("\n\nPlayer 2: %s", playerTwo);
    printf("\nScore: %d", playerTwoScore);

    printf("\n\nTotal Games Played: %d", totalGames);

    printf("\n----------------------------------------\n");

    if (playerOneScore > playerTwoScore)
    {
        printf("\nCurrent Leader: %s", playerOne);
    }
    else if (playerTwoScore > playerOneScore)
    {
        printf("\nCurrent Leader: %s", playerTwo);
    }
    else
    {
        printf("\nCurrent Result: Draw");
    }

    printf("\n========================================\n");
}

/* Main function for playing one round */

void playRound(
    char playerOne[],
    char playerTwo[],
    int *playerOneScore,
    int *playerTwoScore,
    int *totalGames
)
{
    char word[50];
    char hiddenWord[50];
    char hint[100];

    char guess;

    int guessedLetters[26] = {0};

    int attempts = 6;
    int wrongGuesses = 0;

    int i;
    int found;
    int hintUsed = 0;

    int gameWon = 0;

    clearScreen();
    displayTitle();

    printf("\n%s is selecting a secret word.", playerOne);
    printf("\n%s, please enter the word and hint.\n", playerOne);

    getSecretWord(word, hint);

    /* Prepare the hidden word */

    for (i = 0; word[i] != '\0'; i++)
    {
        if (word[i] == ' ')
        {
            hiddenWord[i] = ' ';
        }
        else
        {
            hiddenWord[i] = '_';
        }
    }

    hiddenWord[i] = '\0';

    /* Clear the screen so Player 2 cannot see the word */

    clearScreen();
    displayTitle();

    printf("\nPlayer 2: %s", playerTwo);
    printf("\nYour task is to guess the hidden word.");
    printf("\nYou have six wrong attempts.");
    printf("\nEnter ? whenever you need your hint.\n");

    /* Game loop */

    while (attempts > 0 && strcmp(word, hiddenWord) != 0)
    {
        displayHangman(wrongGuesses);
        displayHiddenWord(hiddenWord);
        displayUsedLetters(guessedLetters);

        printf("\nAttempts Remaining: %d", attempts);

        guess = getPlayerGuess(guessedLetters);

        /* Hint system */

        if (guess == '?')
        {
            if (hintUsed == 0)
            {
                printf("\nYour hint is: %s\n", hint);
                hintUsed = 1;
            }
            else
            {
                printf("\nYou have already used your hint!\n");
            }

            pauseScreen();
            clearScreen();
            displayTitle();

            continue;
        }

        /* Mark the letter as guessed */

        guessedLetters[guess - 'A'] = 1;

        found = 0;

        /* Check the guessed letter in the secret word */

        for (i = 0; word[i] != '\0'; i++)
        {
            if (word[i] == guess)
            {
                hiddenWord[i] = guess;
                found = 1;
            }
        }

        /* Display the result of the guess */

        if (found == 1)
        {
            printf("\nCorrect Guess!");
            printf("\nThe letter %c is in the word.\n", guess);
        }
        else
        {
            printf("\nWrong Guess!");
            printf("\nThe letter %c is not in the word.\n", guess);

            attempts--;
            wrongGuesses++;
        }

        /* Check whether Player 2 has guessed the word */

        if (strcmp(word, hiddenWord) == 0)
        {
            gameWon = 1;
        }

        if (attempts > 0 && gameWon == 0)
        {
            pauseScreen();
            clearScreen();
            displayTitle();
        }
    }

    /* Display the final hangman figure */

    displayHangman(wrongGuesses);
    displayHiddenWord(hiddenWord);

    printf("\n========================================\n");

    /* Check the winner */

    if (gameWon == 1)
    {
        printf("\nCONGRATULATIONS!");
        printf("\n%s guessed the correct word!", playerTwo);
        printf("\n%s wins this round!\n", playerTwo);

        (*playerTwoScore)++;
    }
    else
    {
        printf("\nGAME OVER!");
        printf("\n%s could not guess the word.", playerTwo);
        printf("\nThe correct word was: %s", word);
        printf("\n%s wins this round!\n", playerOne);

        (*playerOneScore)++;
    }

    (*totalGames)++;

    printf("\n========================================\n");

    printf("\nROUND RESULT");

    printf("\n%s Score: %d", playerOne, *playerOneScore);
    printf("\n%s Score: %d", playerTwo, *playerTwoScore);
    printf("\nTotal Games: %d", *totalGames);

    printf("\n========================================\n");

    pauseScreen();
}