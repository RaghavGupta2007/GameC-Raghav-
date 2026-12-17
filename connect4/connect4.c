#include <stdio.h>

#define ROWS 6
#define COLS 7
#define CONNECT 4

/* Initialize the game board */
void initializeBoard(char board[ROWS][COLS])
{
    int i, j;

    for (i = 0; i < ROWS; i++)
    {
        for (j = 0; j < COLS; j++)
        {
            board[i][j] = '.';
        }
    }
}

/* Display the game board */
void displayBoard(char board[ROWS][COLS])
{
    int i, j;

    printf("\n");

    for (i = 0; i < ROWS; i++)
    {
        printf("|");

        for (j = 0; j < COLS; j++)
        {
            printf(" %c |", board[i][j]);
        }

        printf("\n");
    }

    printf("-----------------------------\n");
    printf("  1   2   3   4   5   6   7\n\n");
}

/* Check whether a column is full */
int isColumnFull(char board[ROWS][COLS], int col)
{
    return board[0][col] != '.';
}

/* Place a disc in the selected column */
int dropDisc(char board[ROWS][COLS], int col, char player)
{
    int row;

    if (col < 0 || col >= COLS)
        return 0;

    if (isColumnFull(board, col))
        return 0;

    /* Find the lowest available position */
    for (row = ROWS - 1; row >= 0; row--)
    {
        if (board[row][col] == '.')
        {
            board[row][col] = player;
            return 1;
        }
    }

    return 0;
}

/* Count consecutive discs in a direction */
int countDirection(char board[ROWS][COLS],
                   int row, int col,
                   int dr, int dc,
                   char player)
{
    int count = 0;

    row += dr;
    col += dc;

    while (row >= 0 && row < ROWS &&
           col >= 0 && col < COLS &&
           board[row][col] == player)
    {
        count++;
        row += dr;
        col += dc;
    }

    return count;
}

/* Check whether a player has connected four discs */
int checkWinner(char board[ROWS][COLS],
                int row, int col, char player)
{
    int directions[4][2] = {
        {0, 1},   /* Horizontal */
        {1, 0},   /* Vertical */
        {1, 1},   /* Diagonal downward */
        {1, -1}   /* Diagonal upward */
    };

    int i;
    int count;

    for (i = 0; i < 4; i++)
    {
        int dr = directions[i][0];
        int dc = directions[i][1];

        count = 1;

        count += countDirection(board, row, col,
                                dr, dc, player);

        count += countDirection(board, row, col,
                                -dr, -dc, player);

        if (count >= CONNECT)
            return 1;
    }

    return 0;
}

/* Check whether the board is full */
int isBoardFull(char board[ROWS][COLS])
{
    int j;

    for (j = 0; j < COLS; j++)
    {
        if (board[0][j] == '.')
            return 0;
    }

    return 1;
}

/* Read and validate player input */
int getPlayerMove(char board[ROWS][COLS], char player)
{
    int col;

    while (1)
    {
        printf("Player %c, select column (1-7): ", player);

        if (scanf("%d", &col) != 1)
        {
            int ch;

            printf("Invalid input! Enter a number.\n");

            while ((ch = getchar()) != '\n' && ch != EOF)
                ;

            continue;
        }

        if (col < 1 || col > COLS)
        {
            printf("Select a column between 1 and 7.\n");
            continue;
        }

        col--;

        if (isColumnFull(board, col))
        {
            printf("Column is full! Choose another column.\n");
            continue;
        }

        return col;
    }
}

/* Execute one game */
void playGame(void)
{
    char board[ROWS][COLS];
    char currentPlayer = 'X';
    int col;
    int row;

    initializeBoard(board);

    while (1)
    {
        displayBoard(board);

        col = getPlayerMove(board, currentPlayer);

        dropDisc(board, col, currentPlayer);

        /* Find the row where the disc was placed */
        for (row = 0; row < ROWS; row++)
        {
            if (board[row][col] == currentPlayer)
                break;
        }

        /* Check winning condition */
        if (checkWinner(board, row, col, currentPlayer))
        {
            displayBoard(board);
            printf("Player %c wins!\n", currentPlayer);
            break;
        }

        /* Check draw condition */
        if (isBoardFull(board))
        {
            displayBoard(board);
            printf("Game Draw!\n");
            break;
        }

        /* Switch players */
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
}

/* Main function */
int main(void)
{
    char choice;

    do
    {
        playGame();

        printf("\nPlay again? (Y/N): ");
        scanf(" %c", &choice);

    } while (choice == 'Y' || choice == 'y');

    printf("\nThanks for playing Connect Four!\n");

    return 0;
}
