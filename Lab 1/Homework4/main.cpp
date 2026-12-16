#include <iostream>
#include <cstdlib>   // For rand() and srand()
#include <ctime>     // For time()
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
        srand(time(0));         // Initialize random seed for computer moves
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

    // Check for a winner
    char getWinner() {

        // Check rows and columns
        for (int i = 0; i < 3; i++) {

            // Check all 3 rows
            if (board[i][0] == board[i][1] &&
                board[i][1] == board[i][2] &&
                board[i][0] != ' ')
                return board[i][0];

            // Check all 3  columns
            if (board[0][i] == board[1][i] &&
                board[1][i] == board[2][i] &&
                board[0][i] != ' ')
                return board[0][i];
        }

        // Check 2 diagonals across the board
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
                    return false;
            }
        }
        return true;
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

    // Computer's move: randomly selects an empty cell
    void computerMove() {
        int row, col;

        // Find a random empty cell
        do {
            row = rand() % 3;
            col = rand() % 3;
        } while (board[row][col] != ' ');

        cout << "Computer chooses: " << row + 1 << " " << col + 1 << endl;
        putMark(row, col);
    }
};

// Main function to run the TicTacToe game
int main() {
    TicTacToe game;
    int row, col;
    char winner = ' ';

    // Display welcome message
    cout << "Tic-Tac-Toe: Player (O) vs Computer (X)" << endl;

    while (true) {

        game.displayBoard();

        // Display current player's turn and options
        if (game.getCurrentPlayer() == 'O') {
            // Human player's turn
            cout << "Player - Enter row and column (1-3)(Format: # #): ";
            cin >> row >> col;

            // Make sure the cell is empty
            while (row < 1 || row > 3 || col < 1 || col > 3 || 
                   game.getCurrentPlayer() != 'O' || game.isBoardFull() ||
                   game.getCurrentPlayer() == 'O' && game.getWinner() == ' ') {
                if (game.getCurrentPlayer() == 'O' && game.getWinner() != ' ') break;
                if (game.getCurrentPlayer() == 'O' && row >= 1 && row <= 3 && col >= 1 && col <= 3) {
                    break;
                }
                cout << "Invalid move, try again: ";
                cin >> row >> col;
            }

            game.putMark(row - 1, col - 1);

        } else {
            // Computer's turn to make a move after the player has moved
            game.computerMove();
        }

        // Check for winner
        winner = game.getWinner();
        if (winner != ' ') {
            game.displayBoard();
            if (winner == 'O')
                cout << "Player wins!" << endl;
            else
                cout << "Computer wins!" << endl;
            break;
        }

        // Check for draw if the board is full and there is no winner
        if (game.isBoardFull()) {
            game.displayBoard();
            cout << "Draw!" << endl;
            break;
        }

        // Switch player
        game.switchPlayer();
    }

    return 0;
}
