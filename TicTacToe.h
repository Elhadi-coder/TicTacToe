#ifndef TICTACTOE_H
#define TICTACTOE_H

// Prints the current Tic Tac Toe board
void PrintGameBoard(char SquersIndex[3][3]);

// Checks if there is a winner
// Returns 1 if a player wins, otherwise 0
int CheckWin(char SquersIndex[3][3]);

// Checks if the board is full (tie game)
// Returns 1 if tie, otherwise 0
int CheckTie(char SquersIndex[3][3]);

#endif