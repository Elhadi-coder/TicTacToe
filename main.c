/*
-----------------------------------------
Tic Tac Toe Game
Author: Mohamed Elhadi

Features:
- Player vs Player
- Player vs Computer
- Score system
- Input validation
-----------------------------------------
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>
#include "TicTacToe.h"

int main()
{
    system("cls");     // Clear the screen at the start
    srand(time(NULL)); // Initialize random generator for computer moves

    int Choise, row, col;
    int GameMode;    // 1 = Player vs Player, 2 = Player vs Computer
    int AskForNames; // Whether to enter custom player names

    char FirstPlayerName[50] = "First Player";
    char SecondPlayerName[50] = "Second Player";
    char GameChar = 'X'; // Current player's symbol

    char SquersIndex[3][3] = {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'}};

    // ------------------ Welcome Screen ------------------
    printf("*************************************\n");
    printf(" *   Tic_Tac_Toe Game Developed By  * \n");
    printf(" *         Mohamed Elhadi           * \n");
    printf("*************************************\n\n");

    printf("Press Enter To Continue ...");
    getchar();
    system("cls");

    // ------------------ Select Game Mode ------------------
    printf("Select Game Mode:\n");
    printf("1 - Player vs Player\n");
    printf("2 - Player vs Computer\n");

    do
    {
        printf("Choice: ");
        scanf("%d", &GameMode);
        if (GameMode != 1 && GameMode != 2)
            printf("Please enter 1 or 2\n");
    } while (GameMode != 1 && GameMode != 2);

    getchar(); // Clear newline from input buffer
    system("cls");

    // ------------------ Ask for Player Names ------------------
    printf("1 - Print Your Name(s)\n");
    printf("2 - Ignore\n");

    do
    {
        printf("Choice: ");
        scanf("%d", &AskForNames);
        getchar(); // Clear newline
        if (AskForNames != 1 && AskForNames != 2)
            printf("Please enter 1 or 2\n");
    } while (AskForNames != 1 && AskForNames != 2);

    system("cls");

    if (AskForNames == 1)
    {
        printf("Enter First Player Name:\n");
        fgets(FirstPlayerName, sizeof(FirstPlayerName), stdin);
        FirstPlayerName[strcspn(FirstPlayerName, "\n")] = '\0'; // Remove newline

        if (GameMode == 1)
        {
            printf("Enter Second Player Name:\n");
            fgets(SecondPlayerName, sizeof(SecondPlayerName), stdin);
            SecondPlayerName[strcspn(SecondPlayerName, "\n")] = '\0';
        }
        else
        {
            strcpy(SecondPlayerName, "Computer"); // Set default name for computer
        }
    }

    char turn[50];
    strcpy(turn, FirstPlayerName); // First turn always First Player

    int FirstPlayerScore = 0;
    int SecondPlayerScore = 0;
    int Exit = 0;

    // ------------------ Main Game Loop ------------------
    while (1)
    {
        system("cls");

        // Print current scores
        printf("Score:\n\n");
        printf("%s : %d    %s : %d\n\n", FirstPlayerName, FirstPlayerScore, SecondPlayerName, SecondPlayerScore);

        // Print current board
        PrintGameBoard(SquersIndex);

        printf("\nTurn: %s\n\n", turn);

        // ------------------ Player Move ------------------
        do
        {
            if (GameMode == 2 && strcmp(turn, "Computer") == 0)
            {
                Choise = rand() % 9 + 1; // Random move 1-9 for computer
                printf("Computer chose: %d\n", Choise);
                Sleep(1000);
            }
            else
            {
                printf("Give Me Your Choice (1-9): ");
                scanf("%d", &Choise);
            }

            // Convert choice to row and column
            row = (Choise - 1) / 3;
            col = (Choise - 1) % 3;

            // Validate input
            if (Choise < 1 || Choise > 9 || SquersIndex[row][col] == 'X' || SquersIndex[row][col] == 'O')
            {
                printf("Invalid choice or square already taken. Try again.\n");
                Sleep(1000);
                Choise = 0; // Force repeat
            }

        } while (Choise < 1 || Choise > 9 || SquersIndex[row][col] == 'X' || SquersIndex[row][col] == 'O');

        // Place the player's symbol on the board
        SquersIndex[row][col] = GameChar;

        // ------------------ Check Win ------------------
        if (CheckWin(SquersIndex))
        {
            system("cls");
            PrintGameBoard(SquersIndex);
            printf("Winner: %s\n", turn);

            if (GameChar == 'X')
                FirstPlayerScore++;
            else
                SecondPlayerScore++;

            printf("1 - Continue\n0 - Exit\n");
            scanf("%d", &Exit);
            if (Exit == 0)
                break;

            // Reset board
            char initial[3][3] = {
                {'1', '2', '3'},
                {'4', '5', '6'},
                {'7', '8', '9'}};
            memcpy(SquersIndex, initial, sizeof(SquersIndex));

            GameChar = 'X';
            strcpy(turn, FirstPlayerName);
            continue;
        }

        // ------------------ Check Tie ------------------
        if (CheckTie(SquersIndex))
        {
            system("cls");
            PrintGameBoard(SquersIndex);
            printf("It's a Tie!\n");

            printf("1 - Continue\n0 - Exit\n");
            scanf("%d", &Exit);
            if (Exit == 0)
                break;

            char initial[3][3] = {
                {'1', '2', '3'},
                {'4', '5', '6'},
                {'7', '8', '9'}};
            memcpy(SquersIndex, initial, sizeof(SquersIndex));

            GameChar = 'X';
            strcpy(turn, FirstPlayerName);
            continue;
        }

        // ------------------ Switch Turn ------------------
        if (GameChar == 'X')
        {
            GameChar = 'O';
            strcpy(turn, SecondPlayerName);
        }
        else
        {
            GameChar = 'X';
            strcpy(turn, FirstPlayerName);
        }
    }

    // ------------------ Game Over ------------------
    printf("Final Score: %s %d - %s %d\n", FirstPlayerName, FirstPlayerScore, SecondPlayerName, SecondPlayerScore);
    printf("Thanks for playing!\n");

    return 0;
}