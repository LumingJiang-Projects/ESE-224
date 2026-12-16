#include <stdio.h>

// This is the structure definition for the TicTacToe game
typedef struct {
    char board[3][3];
} TicTacToe;

// Required function prototypes to check for winner, check if board is full, clear the board, put a mark, and display the board
int IsBoardFull(TicTacToe *game);
void ClearBoard(TicTacToe *game);
void PutMark(TicTacToe *game, char K, int I, int J);
char GetWinner(TicTacToe *game);
void DisplayBoard(TicTacToe *game);

// This functions clears the board of previous marks
void ClearBoard(TicTacToe *game) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            game->board[i][j] = ' ';
        }
    }
}

// This function places a mark (K) at the specified row (I) and column (J)
void PutMark(TicTacToe *game, char K, int I, int J) {
    game->board[I][J] = K;
}

// This function checks for a winner and returns 'O', 'X', or ' ' if there is no winner
char GetWinner(TicTacToe *game) {
    int i;

    // Check rows, columns, and diagonals for 8 different win conditions
    for (i = 0; i < 3; i++) {

        // Check rows
        if (game->board[i][0] == game->board[i][1] &&
            game->board[i][1] == game->board[i][2] &&
            game->board[i][0] != ' ')
            return game->board[i][0];

        // Check columns
        if (game->board[0][i] == game->board[1][i] &&
            game->board[1][i] == game->board[2][i] &&
            game->board[0][i] != ' ')
            return game->board[0][i];
    }

    // Check diagonals
    if (game->board[0][0] == game->board[1][1] &&
        game->board[1][1] == game->board[2][2] &&
        game->board[0][0] != ' ')
        return game->board[0][0];
    // Check diagonals
    if (game->board[0][2] == game->board[1][1] &&
        game->board[1][1] == game->board[2][0] &&
        game->board[0][2] != ' ')
        return game->board[0][2];

    return ' ';
}

// This function displays the current state of the board
void DisplayBoard(TicTacToe *game) {
    int i, j;
    printf("\n");
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf(" %c ", game->board[i][j]);
            if (j < 2) printf("|");
        }
        printf("\n");
        if (i < 2) printf("---+---+---\n");
    }
    printf("\n");
}

// This function checks if the board is full so it can declare a draw
int IsBoardFull(TicTacToe *game) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (game->board[i][j] == ' ')
                return 0;  // Board is not full
        }
    }
    return 1;  // Board is full
}

// Main function to run the TicTacToe game
int main() {
    TicTacToe game;
    int i, j;
    char winner = ' ';

    ClearBoard(&game); // This helps to clear the board before starting the game

    while (winner == ' ') {

        // Player 1 functionality
        printf("Player 1 - Enter Row and Column (Format: # #): ");
        scanf("%d %d", &i, &j);
        PutMark(&game, 'O', i - 1, j - 1); 
        DisplayBoard(&game);
        winner = GetWinner(&game); 
        if (winner != ' ') break; // Check if Player 1 has won
        if (IsBoardFull(&game)) break; // Check for draw

        // Player 2 functionality
        printf("Player 2 - Enter Row and Column (Format: # #): ");
        scanf("%d %d", &i, &j);
        PutMark(&game, 'X', i - 1, j - 1);
        DisplayBoard(&game);
        winner = GetWinner(&game); // Check if Player 2 has won
        if (IsBoardFull(&game)) break; // Check for draw
    }

    // Prints the result of the game after both players are done with the game
   if (winner == 'O') {
        printf("Player 1 wins!\n");
    } else if (winner == 'X') {
        printf("Player 2 wins!\n");
    } else {
        printf("Draw!\n");
    }
    return 0;
}