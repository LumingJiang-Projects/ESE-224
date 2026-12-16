#include <iostream>
using namespace std;

// TicTacToe class definition  
class TicTacToe {
private:
    char board[3][3];   // 3x3 board representation   
    char currentPlayer; // Current player ('O' or 'X')   

public:
    // Constructor to initialize the game
    TicTacToe() {
        clearBoard(); // Initialize the board
        currentPlayer = 'O';   // Player 1 starts with O
    }

    // Clear the board
    void clearBoard() {
        for (int row = 0; row < 3; row++) {
            for (int col = 0; col < 3; col++) {
                board[row][col] = ' ';
            }
        }
    }

    // Place the current player's mark
    void putMark(int row, int col) {
        board[row][col] = currentPlayer;
    }

    // Check for a winner since there are 8 possible win conditions
    char getWinner() {

        // Check rows and columns
        for (int i = 0; i < 3; i++) {

            // Checks rows
            if (board[i][0] == board[i][1] &&
                board[i][1] == board[i][2] &&
                board[i][0] != ' ')
                return board[i][0];

            // Checks columns
            if (board[0][i] == board[1][i] &&
                board[1][i] == board[2][i] &&
                board[0][i] != ' ')
                return board[0][i];
        }

        // Check diagonals
        if (board[0][0] == board[1][1] &&
            board[1][1] == board[2][2] &&
            board[0][0] != ' ')
            return board[0][0];

        if (board[0][2] == board[1][1] &&
            board[1][1] == board[2][0] &&
            board[0][2] != ' ')
            return board[0][2];

        return ' ';
    }

    // Check if the board is full
    bool isBoardFull() {
        for (int row = 0; row < 3; row++) {
            for (int col = 0; col < 3; col++) {
                if (board[row][col] == ' ')
                    return false; // Found an empty cell
            }
        }
        return true; // No empty cells found
    }

    // Display the board
    void displayBoard() {
        cout << endl;
        for (int row = 0; row < 3; row++) {
            for (int col = 0; col < 3; col++) {
                cout << " " << board[row][col] << " ";
                if (col < 2) cout << "|";
            }
            cout << endl;
            if (row < 2) cout << "---+---+---" << endl;
        }
        cout << endl;
    }

    // Switch turns between Player 1 and Player 2
    void switchPlayer() {
        if (currentPlayer == 'O')
            currentPlayer = 'X';
        else
            currentPlayer = 'O';
    }

    // Get the current player's symbol
    char getCurrentPlayer() {
        return currentPlayer;
    }
};

// Main function to run the TicTacToe game
int main() {
    TicTacToe game;
    int row, col;
    char winner = ' ';

    // This helps run the game until there's a winner or a draw
    while (true) {

        game.displayBoard();

        // Prompts the current player for user input by entering the row and column
        if (game.getCurrentPlayer() == 'O')
            cout << "Player 1 - Enter row and column (1-3)(Format: # #): ";
        else
            cout << "Player 2 - Enter row and column (1-3)(Format: # #): ";

        cin >> row >> col;

        // Place the mark on the board
        game.putMark(row - 1, col - 1);

        // Check for winner using if statements
        winner = game.getWinner();
        if (winner != ' ') {
            game.displayBoard();
            if (winner == 'O')
                cout << "Player 1 wins!" << endl;
            else
                cout << "Player 2 wins!" << endl;
            break;
        }

        // Check for draw if the board is full
        if (game.isBoardFull()) {
            game.displayBoard();
            cout << "Draw!" << endl;
            break;
        }

        // Switch to the other player
        game.switchPlayer();
    }

    return 0;
}
