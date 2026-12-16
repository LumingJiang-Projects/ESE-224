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
        board[row][col] = currentPlayer;
    }

    // Remove the opponent's mark
    bool removeOpponentMark(int row, int col) {
        char opponent = (currentPlayer == 'O') ? 'X' : 'O';

        if (board[row][col] == opponent) {
            board[row][col] = ' ';
            return true;
        }
        return false;
    }

    // Check for a winner
    char getWinner() {

        // Check rows and columns
        for (int i = 0; i < 3; i++) {

            // checks for all 3 Rows
            if (board[i][0] == board[i][1] &&
                board[i][1] == board[i][2] &&
                board[i][0] != ' ')
                return board[i][0];

            // Check for all 3 Columns
            if (board[0][i] == board[1][i] &&
                board[1][i] == board[2][i] &&
                board[0][i] != ' ')
                return board[0][i];
        }

        // Checks for the 2 Diagonals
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

    // Check if the board is full the game is considered a draw if there are no more empty spaces and no winner
    bool isBoardFull() {
        for (int row = 0; row < 3; row++) {
            for (int col = 0; col < 3; col++) {
                if (board[row][col] == ' ')
                    return false;
            }
        }
        return true;
    }

    // Display the board after each move is inputted by the user 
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

    // Get current player to determine which player's turn it is
    char getCurrentPlayer() {
        return currentPlayer;
    }
};

// Main function to run the TicTacToe game
int main() {
    TicTacToe game;
    int row, col;
    int choice;
    char winner = ' ';

    while (true) {

        game.displayBoard();

        // Display current player's turn and options
        if (game.getCurrentPlayer() == 'O')
            cout << "Player 1 (O)\n";
        else
            cout << "Player 2 (X)\n";

        // This prompts the user to choose between either placing a mark or removing an opponent's mark
        // Cout is like printf in C and Cin is like scanf in C
        cout << "Choose an action:\n";
        cout << "1. Place a mark\n";
        cout << "2. Remove opponent's mark\n";
        cout << "Enter choice (1 or 2): ";
        cin >> choice;

        //Conditional statements to determine which action the user wants to ake
        if (choice == 1) {
            cout << "Enter row and column (1-3)(Format: # #): ";
            cin >> row >> col;
            game.putMark(row - 1, col - 1);
        }
        else if (choice == 2) {
            cout << "Enter row and column of opponent's mark to remove (1-3)(Format: # #): ";
            cin >> row >> col;

            // If the user tries to remove a mark that is not the opponent's mark, it will prompt them to try again
            if (!game.removeOpponentMark(row - 1, col - 1)) {
                cout << "Invalid removal! Try again.\n";
                continue;
            }
        }
        else {
            cout << "Invalid choice! Try again.\n";
            continue;
        }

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

        game.switchPlayer();
    }

    return 0;
}
