#include <iostream>
using namespace std;

char board[3][3] = {{'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'}};
char turn = 'X';
int choice;

// Function declarations
void displayBoard();
bool checkWin();
void playerTurn(char currentPlayer);

int main() {
    for (int turnCount = 0; turnCount < 9; turnCount++) {
        displayBoard();
        
        // Function pointer to handle player turns
        void (*turnHandler)(char) = playerTurn;
        turnHandler(turn); // Call the function using the function pointer

        if (checkWin()) {
            displayBoard();
            cout << "Player " << turn << " wins!\n";
            return 0;
        }

        turn = (turn == 'X') ? 'O' : 'X'; // Switch turn
    }

    displayBoard();
    cout << "It's a draw!\n";
    return 0;
}

void displayBoard() {
    cout << "Player 1 [X]  -  Player 2 [O]\n\n";
    cout << "     |     |     \n";
    cout << "  " << board[0][0] << "  |  " << board[0][1] << "  |  " << board[0][2] << "\n";
    cout << "_____|_____|_____\n";
    cout << "     |     |     \n";
    cout << "  " << board[1][0] << "  |  " << board[1][1] << "  |  " << board[1][2] << "\n";
    cout << "_____|_____|_____\n";
    cout << "     |     |     \n";
    cout << "  " << board[2][0] << "  |  " << board[2][1] << "  |  " << board[2][2] << "\n";
    cout << "     |     |     \n";
}

bool checkWin() {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] || 
            board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return true;
        }
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] || 
        board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return true;
    }
    return false;
}

void playerTurn(char currentPlayer) {
    int row, col;
    while (true) {
        cout << "Player " << currentPlayer << ", enter a number: ";
        cin >> choice;

        row = (choice - 1) / 3;
        col = (choice - 1) % 3;

        if (choice < 1 || choice > 9 || board[row][col] == 'X' || board[row][col] == 'O') {
            cout << "Invalid move, try again.\n";
        } else {
            board[row][col] = currentPlayer;
            break; // Exit the loop on a valid move
        }
    }
}