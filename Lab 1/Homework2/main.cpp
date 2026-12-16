#include <iostream>
using namespace std;

// TicTacToe class definition  
class TicTacToe {
private:
    char board[3][3];      // 3x3 board representation   
    char currentPlayer;    // Current player ('O' or 'X')

    // Store all moves (max 9 possible moves)
    int moveRow[9];
    int moveCol[9];
    int moveCount;         // Total number of moves made

public:
    // Constructor to start the game 
    TicTacToe() {
        clearBoard();
        currentPlayer = 'O';
        moveCount = 0;
    }

    // Clear the board to initialize the game 
    void clearBoard() {
        for (int row = 0; row < 3; row++) {
            for (int col = 0; col < 3; col++) {
                board[row][col] = ' ';
            }
        }
    }

    // Place the current player's mark
    void putMark(int row, int col) {

        // If 6 moves have already happened, remove the move from exactly 6 turns ago
        if (moveCount >= 6) {
            int removeIndex = moveCount - 6;
            board[moveRow[removeIndex]][moveCol[removeIndex]] = ' ';
        }

        // Store new move
        moveRow[moveCount] = row;
        moveCol[moveCount] = col;

        board[row][col] = currentPlayer;
        moveCount++;
    }

    // Check for a winner for all 8 conditions
    char getWinner() {
        for (int i = 0; i < 3; i++) {
            // Check for Rows
            if (board[i][0] == board[i][1] &&
                board[i][1] == board[i][2] &&
                board[i][0] != ' ')
                return board[i][0];
            // Check for Columns
            if (board[0][i] == board[1][i] &&
                board[1][i] == board[2][i] &&
                board[0][i] != ' ')
                return board[0][i];
        }

        // Check forDiagonals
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

    // Switch turns
    void switchPlayer() {
        currentPlayer = (currentPlayer == 'O') ? 'X' : 'O';
    }

    char getCurrentPlayer() {
        return currentPlayer;
    }
};

// Main function
int main() {
    TicTacToe game;
    int row, col;
    char winner = ' ';

    while (true) {

        game.displayBoard();

        // Display current player's turn
        if (game.getCurrentPlayer() == 'O')
            cout << "Player 1 (O) - Enter row and column (1-3)(Format: # #): ";
        else
            cout << "Player 2 (X) - Enter row and column (1-3)(Format: # #): ";

        cin >> row >> col;

        // Validate if the input is within range
        if (row < 1 || row > 3 || col < 1 || col > 3) {
            cout << "Invalid input. Try again." << endl;
            continue;
        }

        game.putMark(row - 1, col - 1); // Place the mark

        // Check for winner
        winner = game.getWinner();
        if (winner != ' ') {
            game.displayBoard();
            if (winner == 'O')
                cout << "Player 1 wins!" << endl;
            else
                cout << "Player 2 wins!" << endl;
            break;
        }

        // Check for draw
        if (game.isBoardFull()) {
            game.displayBoard();
            cout << "Draw!" << endl;
            break;
        }

        game.switchPlayer(); // Switch turns
    }

    return 0;
}
