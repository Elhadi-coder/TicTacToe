#include <stdio.h>
#include "TicTacToe.h"

// -----------------------------------------------------
// PrintGameBoard
// This function prints the current state of the board
// -----------------------------------------------------
void PrintGameBoard(char SquersIndex[3][3])
{
    printf("   ____ ____ ____ \n");
    printf("  | %c  | %c  | %c  |\n", SquersIndex[0][0], SquersIndex[0][1], SquersIndex[0][2]);
    printf("  |____|____|____|\n");
    printf("  | %c  | %c  | %c  |\n", SquersIndex[1][0], SquersIndex[1][1], SquersIndex[1][2]);
    printf("  |____|____|____|\n");
    printf("  | %c  | %c  | %c  |\n", SquersIndex[2][0], SquersIndex[2][1], SquersIndex[2][2]);
    printf("  |____|____|____|\n\n");
}

// -----------------------------------------------------
// CheckWin
// This function checks all winning conditions
// Rows
// Columns
// Diagonals
// -----------------------------------------------------
int CheckWin(char SquersIndex[3][3])
{
    int i;

    // Check rows
    for (i = 0; i < 3; i++)
        if (SquersIndex[i][0] == SquersIndex[i][1] && SquersIndex[i][1] == SquersIndex[i][2])
            return 1;

    // Check columns
    for (i = 0; i < 3; i++)
        if (SquersIndex[0][i] == SquersIndex[1][i] && SquersIndex[1][i] == SquersIndex[2][i])
            return 1;

    // Check main diagonal
    if (SquersIndex[0][0] == SquersIndex[1][1] && SquersIndex[1][1] == SquersIndex[2][2])
        return 1;

    // Check second diagonal
    if (SquersIndex[0][2] == SquersIndex[1][1] && SquersIndex[1][1] == SquersIndex[2][0])
        return 1;

    return 0;
}

// -----------------------------------------------------
// CheckTie
// This function checks if the board is full
// If no empty squares remain, the game is a tie
// -----------------------------------------------------
int CheckTie(char SquersIndex[3][3])
{
    int i, j;

    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            if (SquersIndex[i][j] != 'X' && SquersIndex[i][j] != 'O')
                return 0;

    return 1;
}