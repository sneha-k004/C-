#include <iostream>
using namespace std;

class TicTacToe {
private:
    char board[3][3];        
    char currentPlayer;     

public:
    
    TicTacToe() {
        currentPlayer = 'X';
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                board[i][j] = ' ';
    }

    
    void displayBoard() {
        cout << "\n";
        for (int i = 0; i < 3; ++i) {
            cout << " ";
            for (int j = 0; j < 3; ++j) {
                cout << board[i][j];
                if (j < 2) cout << " | ";
            }
            cout << "\n";
            if (i < 2) cout << "---|---|---\n";
        }
        cout << "\n";
    }

    
    void switchPlayer() {
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    
    bool takeInput() {
        int pos;
        cout << "Player " << currentPlayer << ", enter position (1-9): ";
        cin >> pos;

        if (pos < 1 || pos > 9) {
            cout << "Invalid position! Try again.\n";
            return false;
        }

        int row = (pos - 1) / 3;
        int col = (pos - 1) % 3;

        if (board[row][col] != ' ') {
            cout << "Position already taken! Try again.\n";
            return false;
        }

        board[row][col] = currentPlayer;
        return true;
    }

 
    bool checkWin() {
   
        for (int i = 0; i < 3; ++i) {
            if ((board[i][0] == currentPlayer && board[i][1] == currentPlayer && board[i][2] == currentPlayer) ||
                (board[0][i] == currentPlayer && board[1][i] == currentPlayer && board[2][i] == currentPlayer))
                return true;
        }
       
        if ((board[0][0] == currentPlayer && board[1][1] == currentPlayer && board[2][2] == currentPlayer) ||
            (board[0][2] == currentPlayer && board[1][1] == currentPlayer && board[2][0] == currentPlayer))
            return true;

        return false;
    }

    bool checkDraw() {
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (board[i][j] == ' ')
                    return false;
        return true;
    }

   
    void playGame() {
        bool gameOver = false;
        while (!gameOver) {
            displayBoard();
            if (!takeInput())
                continue;

            if (checkWin()) {
                displayBoard();
                cout << "Player " << currentPlayer << " wins!\n";
                gameOver = true;
            } else if (checkDraw()) {
                displayBoard();
                cout << "It's a draw!\n";
                gameOver = true;
            } else {
                switchPlayer();
            }
        }
    }
};

int main() {
    TicTacToe game;
    game.playGame();
    return 0;
}
