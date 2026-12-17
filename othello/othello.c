//othello(reversi)


#include <stdio.h>

char board[8][8];

int dx[] = {-1,-1,-1,0,0,1,1,1};
int dy[] = {-1,0,1,-1,1,-1,0,1};

void setup()
{
    int i, j;

    for(i = 0; i < 8; i++)
        for(j = 0; j < 8; j++)
            board[i][j] = '.';

    board[3][3] = 'W';
    board[3][4] = 'B';
    board[4][3] = 'B';
    board[4][4] = 'W';
}

void display()
{
    int i, j;

    printf("\n  1 2 3 4 5 6 7 8\n");

    for(i = 0; i < 8; i++)
    {
        printf("%d ", i + 1);

        for(j = 0; j < 8; j++)
            printf("%c ", board[i][j]);

        printf("\n");
    }
}

int valid(int r, int c, char player)
{
    int d, x, y, count;

    if(r < 0 || r >= 8 || c < 0 || c >= 8)
        return 0;

    if(board[r][c] != '.')
        return 0;

    for(d = 0; d < 8; d++)
    {
        x = r + dx[d];
        y = c + dy[d];
        count = 0;

        while(x >= 0 && x < 8 && y >= 0 && y < 8 &&
              board[x][y] != '.' && board[x][y] != player)
        {
            count++;
            x += dx[d];
            y += dy[d];
        }

        if(count > 0 && x >= 0 && x < 8 &&
           y >= 0 && y < 8 && board[x][y] == player)
            return 1;
    }

    return 0;
}

int moveExists(char player)
{
    int i, j;

    for(i = 0; i < 8; i++)
        for(j = 0; j < 8; j++)
            if(valid(i, j, player))
                return 1;

    return 0;
}

void makeMove(int r, int c, char player)
{
    int d, x, y;

    board[r][c] = player;

    for(d = 0; d < 8; d++)
    {
        x = r + dx[d];
        y = c + dy[d];

        while(x >= 0 && x < 8 && y >= 0 && y < 8 &&
              board[x][y] != '.' && board[x][y] != player)
        {
            x += dx[d];
            y += dy[d];
        }

        if(x >= 0 && x < 8 && y >= 0 && y < 8 &&
           board[x][y] == player)
        {
            x = r + dx[d];
            y = c + dy[d];

            while(board[x][y] != player)
            {
                board[x][y] = player;
                x += dx[d];
                y += dy[d];
            }
        }
    }
}

int main()
{
    int r, c, black = 0, white = 0;
    int pass = 0, i, j;
    char player = 'B';

    setup();

    while(pass < 2)
    {
        display();

        printf("\nPlayer %c's turn\n", player);

        if(!moveExists(player))
        {
            printf("No valid move. Turn skipped!\n");
            pass++;
            player = (player == 'B') ? 'W' : 'B';
            continue;
        }

        pass = 0;

        printf("Enter row and column: ");
        scanf("%d %d", &r, &c);

        r--;
        c--;

        if(!valid(r, c, player))
        {
            printf("Invalid move! Try again.\n");
            continue;
        }

        makeMove(r, c, player);

        player = (player == 'B') ? 'W' : 'B';
    }

    display();

    for(i = 0; i < 8; i++)
        for(j = 0; j < 8; j++)
        {
            if(board[i][j] == 'B') black++;
            if(board[i][j] == 'W') white++;
        }

    printf("\nFinal Score:\n");
    printf("Black: %d\n", black);
    printf("White: %d\n", white);

    if(black > white)
        printf("Black wins!\n");
    else if(white > black)
        printf("White wins!\n");
    else
        printf("Game is a draw!\n");

    return 0;
}
