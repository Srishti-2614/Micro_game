//NIM//

#include <stdio.h>

int main()
{
    int pile[3] = {3, 4, 5};
    int player = 1;
    int choice, remove;
    int total;
    int playAgain = 1;
    int i;

    printf("=================================\n");
    printf("          NIM GAME\n");
    printf("=================================\n");

    while(playAgain == 1)
    {
        // Reset piles for a new game
        pile[0] = 3;
        pile[1] = 4;
        pile[2] = 5;

        player = 1;

        while(1)
        {
            // Display piles
            printf("\nCurrent Piles:\n");

            for(i = 0; i < 3; i++)
            {
                printf("Pile %d: ", i + 1);

                for(int j = 0; j < pile[i]; j++)
                {
                    printf("| ");
                }

                printf("(%d sticks)\n", pile[i]);
            }

            // Player's turn
            printf("\nPlayer %d's turn\n", player);

            printf("Choose a pile (1-3): ");
            scanf("%d", &choice);

            // Validate pile choice
            if(choice < 1 || choice > 3)
            {
                printf("Invalid pile! Try again.\n");
                continue;
            }

            if(pile[choice - 1] == 0)
            {
                printf("This pile is empty! Choose another pile.\n");
                continue;
            }

            printf("How many sticks do you want to remove? ");
            scanf("%d", &remove);

            // Validate removal
            if(remove <= 0 || remove > pile[choice - 1])
            {
                printf("Invalid number of sticks! Try again.\n");
                continue;
            }

            // Remove sticks
            pile[choice - 1] -= remove;

            printf("Player %d removed %d stick(s).\n",
                   player, remove);

            // Check whether all piles are empty
            total = pile[0] + pile[1] + pile[2];

            if(total == 0)
            {
                printf("\n=================================\n");
                printf("Player %d WINS!\n", player);
                printf("=================================\n");
                break;
            }

            // Switch player
            if(player == 1)
                player = 2;
            else
                player = 1;
        }

        // Replay option
        printf("\nDo you want to play again?\n");
        printf("1. Yes\n");
        printf("0. No\n");
        printf("Enter choice: ");
        scanf("%d", &playAgain);

        if(playAgain != 1)
        {
            playAgain = 0;
            printf("\nThank you for playing Nim!\n");
        }
    }

    return 0;
}
