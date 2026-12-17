//Number Guessing Game//


#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int choice, secret, guess;
    int attempts, maxAttempts;
    int score, totalScore = 0;
    int range, hintUsed, won;
    int playAgain = 1;

    srand(time(0));

    printf("================================\n");
    printf("       NUMBER GUESSING GAME\n");
    printf("================================\n");

    while(playAgain == 1)
    {
        printf("\nSELECT DIFFICULTY\n");
        printf("1. Easy\n");
        printf("2. Medium\n");
        printf("3. Hard\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        // Set difficulty
        if(choice == 1)
        {
            range = 50;
            maxAttempts = 10;
        }
        else if(choice == 2)
        {
            range = 100;
            maxAttempts = 7;
        }
        else if(choice == 3)
        {
            range = 200;
            maxAttempts = 5;
        }
        else
        {
            printf("Invalid choice! Try again.\n");
            continue;
        }

        // Generate random number
        secret = rand() % range + 1;

        attempts = maxAttempts;
        score = 100;
        hintUsed = 0;
        won = 0;

        printf("\nGuess a number between 1 and %d.\n", range);
        printf("You have %d attempts.\n", attempts);

        while(attempts > 0)
        {
            // Hint system
            if(hintUsed == 0)
            {
                int hintChoice;

                printf("\nDo you want a hint?\n");
                printf("1. Yes\n");
                printf("0. No\n");
                printf("Enter choice: ");
                scanf("%d", &hintChoice);

                if(hintChoice == 1)
                {
                    if(secret % 2 == 0)
                        printf("Hint: The number is EVEN.\n");
                    else
                        printf("Hint: The number is ODD.\n");

                    score = score - 15;
                    hintUsed = 1;
                }
            }

            printf("\nEnter your guess: ");
            scanf("%d", &guess);

            if(guess < 1 || guess > range)
            {
                printf("Enter a number within the given range!\n");
                continue;
            }

            if(guess == secret)
            {
                printf("\nCongratulations! You won!\n");
                won = 1;
                break;
            }
            else if(guess > secret)
            {
                printf("Too High! Try a smaller number.\n");
                attempts--;
                score = score - 10;
            }
            else
            {
                printf("Too Low! Try a bigger number.\n");
                attempts--;
                score = score - 10;
            }

            printf("Attempts remaining: %d\n", attempts);
        }

        // Display result
        if(won == 1)
        {
            if(score < 0)
                score = 0;

            printf("\nYour score: %d\n", score);
        }
        else
        {
            score = 0;
            printf("\nGame Over!\n");
            printf("The correct number was: %d\n", secret);
        }

        totalScore = totalScore + score;

        printf("\nYour total score: %d\n", totalScore);

        printf("\nDo you want to play again?\n");
        printf("1. Yes\n");
        printf("0. No\n");
        printf("Enter choice: ");
        scanf("%d", &playAgain);

        if(playAgain != 1)
        {
            playAgain = 0;
            printf("\nThank you for playing!\n");
            printf("Final total score: %d\n", totalScore);
        }
    }

    return 0;
}
