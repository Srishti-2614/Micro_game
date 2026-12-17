//checkers


#include <stdio.h>

int board[8][8];

void setup()
{
    int i, j;

    for(i = 0; i < 8; i++)
        for(j = 0; j < 8; j++)
        {
            board[i][j] = 0;

            if((i + j) % 2 == 1)
            {
                if(i < 3) board[i][j] = 2;
                if(i > 4) board[i][j] = 1;
            }
        }
}

void display()
{
    int i, j;

    printf("\n   1 2 3 4 5 6 7 8\n");

    for(i = 0; i < 8; i++)
    {
        printf("%d  ", i + 1);

        for(j = 0; j < 8; j++)
        {
            if(board[i][j] == 0) printf(". ");
            else if(board[i][j] == 1) printf("r ");
            else if(board[i][j] == 2) printf("b ");
            else if(board[i][j] == 3) printf("R ");
            else printf("B ");
        }

        printf("\n");
    }
}

int valid(int r, int c)
{
    return r >= 0 && r < 8 && c >= 0 && c < 8;
}

int ownPiece(int p, int player)
{
    if(player == 1)
        return p == 1 || p == 3;

    return p == 2 || p == 4;
}

int canMove(int r, int c, int nr, int nc, int player)
{
    int p = board[r][c];
    int dr = nr - r;
    int dc = nc - c;

    if(!valid(nr, nc) || board[nr][nc] != 0)
        return 0;

    if(dr != dc && dr != -dc)
        return 0;

    if(p < 3)
    {
        if(player == 1 && dr > 0) return 0;
        if(player == 2 && dr < 0) return 0;
    }

    if(dr == 1 || dr == -1)
        return 1;

    if(dr == 2 || dr == -2)
    {
        int mr = (r + nr) / 2;
        int mc = (c + nc) / 2;

        return board[mr][mc] != 0 &&
               !ownPiece(board[mr][mc], player);
    }

    return 0;
}

int main()
{
    int player = 1;
    int sr, sc, dr, dc;
    int again = 1;
    int i, j, moves;

    while(again == 1)
    {
        setup();
        player = 1;

        while(1)
        {
            display();

            printf("\nPlayer %d's turn\n", player);
            printf("Enter starting row and column: ");
            scanf("%d %d", &sr, &sc);

            printf("Enter destination row and column: ");
            scanf("%d %d", &dr, &dc);

            sr--; sc--; dr--; dc--;

            if(!valid(sr, sc) || !valid(dr, dc) ||
               !ownPiece(board[sr][sc], player) ||
               !canMove(sr, sc, dr, dc, player))
            {
                continue;
            }

            if(abs(dr - sr) == 2)
                board[(sr + dr) / 2][(sc + dc) / 2] = 0;

            board[dr][dc] = board[sr][sc];
            board[sr][sc] = 0;


            if(player == 1 && dr == 0 && board[dr][dc] == 1)
                board[dr][dc] = 3;


            if(player == 2 && dr == 7 && board[dr][dc] == 2)

                board[dr][dc] = 4;

            moves = 0;

            for(i = 0; i < 8; i++)
                for(j = 0; j < 8; j++)
                    if(ownPiece(board[i][j], 3 - player))
                        moves++;

            if(moves == 0)
            {

                display();

                printf("\nPlayer %d wins!\n", player);
                break;

            }


            player = 3 - player;
        }


        printf("\nPlay again? (1 = Yes, 0 = No): ");

        scanf("%d", &again);

    }

    return 0;

}

