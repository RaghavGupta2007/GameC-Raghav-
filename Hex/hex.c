#include <stdio.h>

#define SIZE 7

#define EMPTY '.'
#define PLAYER_X 'X'
#define PLAYER_O 'O'

char board[SIZE][SIZE];

/*
 * Six possible neighbours in a Hex grid.
 *
 * Each cell has up to six neighbours:
 *   Left, Right
 *   Up, Down
 *   Upper-right, Lower-left
 */
int dr[] = {-1, 1, 0, 0, -1, 1};
int dc[] = { 0, 0,-1, 1,  1,-1};


/* Initialize the board */
void initializeBoard()
{
    int r, c;

    for (r = 0; r < SIZE; r++)
    {
        for (c = 0; c < SIZE; c++)
        {
            board[r][c] = EMPTY;
        }
    }
}


/* Display the Hex board */
void displayBoard()
{
    int r, c;

    printf("\n      ");

    for (c = 0; c < SIZE; c++)
        printf("%d   ", c + 1);

    printf("\n");

    for (r = 0; r < SIZE; r++)
    {
        printf("%d     ", r + 1);

        /* Indentation gives the board a hexagonal appearance */
        for (c = 0; c < r; c++)
            printf("  ");

        for (c = 0; c < SIZE; c++)
        {
            printf("%c", board[r][c]);

            if (c < SIZE - 1)
                printf(" - ");
        }

        printf("\n");

        if (r < SIZE - 1)
        {
            printf("      ");

            for (c = 0; c < r; c++)
                printf("  ");

            for (c = 0; c < SIZE - 1; c++)
                printf("\\ / ");

            printf("\\\n");
        }
    }

    printf("\n");
}


/*
 * Recursive DFS to find a connected path.
 *
 * The function explores all six neighbouring cells.
 */
int findPath(int r, int c, char player,
             int visited[SIZE][SIZE])
{
    int i;
    int nr, nc;

    /* Invalid position */
    if (r < 0 || r >= SIZE ||
        c < 0 || c >= SIZE)
    {
        return 0;
    }

    /* Cell must belong to the current player */
    if (board[r][c] != player)
        return 0;

    /* Already visited */
    if (visited[r][c])
        return 0;

    visited[r][c] = 1;

    /*
     * Player X wins by reaching the bottom row.
     * DFS starts from the top row.
     */
    if (player == PLAYER_X && r == SIZE - 1)
        return 1;

    /*
     * Player O wins by reaching the rightmost column.
     * DFS starts from the leftmost column.
     */
    if (player == PLAYER_O && c == SIZE - 1)
        return 1;

    /* Explore all six neighbours */
    for (i = 0; i < 6; i++)
    {
        nr = r + dr[i];
        nc = c + dc[i];

        if (findPath(nr, nc, player, visited))
            return 1;
    }

    return 0;
}


/* Check whether a player has won */
int checkWinner(char player)
{
    int visited[SIZE][SIZE] = {0};
    int i;

    if (player == PLAYER_X)
    {
        /* Start DFS from every cell in the top row */
        for (i = 0; i < SIZE; i++)
        {
            if (findPath(0, i, player, visited))
                return 1;
        }
    }
    else
    {
        /* Start DFS from every cell in the left column */
        for (i = 0; i < SIZE; i++)
        {
            if (findPath(i, 0, player, visited))
                return 1;
        }
    }

    return 0;
}


/* Place a player's marker */
int makeMove(char player)
{
    int row, col;

    while (1)
    {
        printf("\nPlayer %c, enter row and column (1-%d): ",
               player, SIZE);

        if (scanf("%d %d", &row, &col) != 2)
        {
            printf("Invalid input. Enter two integers.\n");

            /* Clear invalid input */
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            if (ch == EOF)
                return 0;

            continue;
        }

        /* Convert to zero-based indexing */
        row--;
        col--;

        /* Check board boundaries */
        if (row < 0 || row >= SIZE ||
            col < 0 || col >= SIZE)
        {
            printf("Position is outside the board!\n");
            continue;
        }

        /* Check whether the cell is empty */
        if (board[row][col] != EMPTY)
        {
            printf("Cell already occupied! Try again.\n");
            continue;
        }

        board[row][col] = player;

        return 1;
    }
}


/* Main game loop */
void playGame()
{
    char currentPlayer = PLAYER_X;

    initializeBoard();

    printf("\n================================\n");
    printf("          HEX GAME\n");
    printf("================================\n");

    printf("\nPlayer X: Connect TOP to BOTTOM");
    printf("\nPlayer O: Connect LEFT to RIGHT\n");

    while (1)
    {
        displayBoard();

        if (!makeMove(currentPlayer))
        {
            printf("\nInput ended. Game terminated.\n");
            return;
        }

        /* Check whether the current player has won */
        if (checkWinner(currentPlayer))
        {
            displayBoard();

            printf("\n================================\n");
            printf("       PLAYER %c WINS!\n", currentPlayer);
            printf("================================\n");

            break;
        }

        /* Switch players */
        currentPlayer =
            (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }
}


int main()
{
    playGame();

    return 0;
}