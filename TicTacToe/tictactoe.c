#include <stdio.h>

#define SIZE 3

/* Display the game board */
void displayBoard(char board[SIZE][SIZE])
{
    int i, j;

    printf("\n");

    for (i = 0; i < SIZE; i++)
    {
        printf(" ");

        for (j = 0; j < SIZE; j++)
        {
            printf(" %c ", board[i][j]);

            if (j < SIZE - 1)
                printf("|");
        }

        printf("\n");

        if (i < SIZE - 1)
            printf(" ---+---+---\n");
    }

    printf("\n");
}

/* Initialize the board */
void initializeBoard(char board[SIZE][SIZE])
{
    int i, j;
    char position = '1';

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            board[i][j] = position++;
        }
    }
}

/* Check whether a player has won */
int checkWinner(char board[SIZE][SIZE], char player)
{
    int i;

    /* Check rows */
    for (i = 0; i < SIZE; i++)
    {
        if (board[i][0] == player &&
            board[i][1] == player &&
            board[i][2] == player)
            return 1;
    }

    /* Check columns */
    for (i = 0; i < SIZE; i++)
    {
        if (board[0][i] == player &&
            board[1][i] == player &&
            board[2][i] == player)
            return 1;
    }

    /* Check diagonals */
    if (board[0][0] == player &&
        board[1][1] == player &&
        board[2][2] == player)
        return 1;

    if (board[0][2] == player &&
        board[1][1] == player &&
        board[2][0] == player)
        return 1;

    return 0;
}

/* Check whether the board is full */
int isBoardFull(char board[SIZE][SIZE])
{
    int i, j;

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            if (board[i][j] >= '1' &&
                board[i][j] <= '9')
                return 0;
        }
    }

    return 1;
}

/* Accept and validate a player's move */
void makeMove(char board[SIZE][SIZE], char player)
{
    int position;
    int row, col;

    while (1)
    {
        printf("Player %c, enter position (1-9): ", player);

        if (scanf("%d", &position) != 1)
        {
            printf("Invalid input! Enter a number.\n");

            while (getchar() != '\n')
                ;

            continue;
        }

        if (position < 1 || position > 9)
        {
            printf("Position must be between 1 and 9.\n");
            continue;
        }

        row = (position - 1) / SIZE;
        col = (position - 1) % SIZE;

        if (board[row][col] == 'X' ||
            board[row][col] == 'O')
        {
            printf("Position already occupied!\n");
            continue;
        }

        board[row][col] = player;
        break;
    }
}

/* Execute one game */
void playGame(void)
{
    char board[SIZE][SIZE];
    char currentPlayer = 'X';

    initializeBoard(board);

    while (1)
    {
        displayBoard(board);

        makeMove(board, currentPlayer);

        if (checkWinner(board, currentPlayer))
        {
            displayBoard(board);
            printf("Player %c wins!\n", currentPlayer);
            break;
        }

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

    printf("\nThanks for playing!\n");

    return 0;
}