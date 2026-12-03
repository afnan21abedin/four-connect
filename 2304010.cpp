#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

const int ROWS = 6;
const int COLS = 7;
const int EMPTY = 0;
const int PLAYER1 = 1;
const int PLAYER2 = 2;

class ConnectFour {
private:
    vector<vector<int>> board;
    int currentPlayer;
    bool gameOver;
    int winner;

public:
    ConnectFour() {
        board.resize(ROWS, vector<int>(COLS, EMPTY));
        currentPlayer = PLAYER1;
        gameOver = false;
        winner = EMPTY;
        srand(time(0));
    }



    void printBoard() {
        cout << "\n  ";
        for (int j = 0; j < COLS; j++) {
            cout << j + 1 << " ";
        }
        cout << endl;

        for (int i = ROWS - 1; i >= 0; i--) {
            cout << "| ";
            for (int j = 0; j < COLS; j++) {
                if (board[i][j] == EMPTY) {
                    cout << ". ";
                } else if (board[i][j] == PLAYER1) {
                    cout << "X ";
                } else {
                    cout << "O ";
                }
            }
            cout << "|" << endl;
        }
        cout << "+---------------+" << endl;
    }

    bool isValidMove(int col) {
        return col >= 0 && col < COLS && board[ROWS-1][col] == EMPTY;
    }

    void makeMove(int col) {
        if (!isValidMove(col) || gameOver) return;

        for (int row = 0; row < ROWS; row++) {
            if (board[row][col] == EMPTY) {
                board[row][col] = currentPlayer;
                checkWin(row, col);
                currentPlayer = (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1;
                break;
            }
        }
    }

    void checkWin(int row, int col) {
        // Check horizontal
        for (int j = 0; j <= COLS - 4; j++) {
            if (board[row][j] != EMPTY &&
                board[row][j] == board[row][j+1] &&
                board[row][j] == board[row][j+2] &&
                board[row][j] == board[row][j+3]) {
                gameOver = true;
                winner = board[row][j];
                return;
            }
        }

        // Check vertical
        for (int i = 0; i <= ROWS - 4; i++) {
            if (board[i][col] != EMPTY &&
                board[i][col] == board[i+1][col] &&
                board[i][col] == board[i+2][col] &&
                board[i][col] == board[i+3][col]) {
                gameOver = true;
                winner = board[i][col];
                return;
            }
        }

        // Check diagonal (top-left to bottom-right)
        for (int i = 0; i <= ROWS - 4; i++) {
            for (int j = 0; j <= COLS - 4; j++) {
                if (board[i][j] != EMPTY &&
                    board[i][j] == board[i+1][j+1] &&
                    board[i][j] == board[i+2][j+2] &&
                    board[i][j] == board[i+3][j+3]) {
                    gameOver = true;
                    winner = board[i][j];
                    return;
                }
            }
        }

        // Check diagonal (bottom-left to top-right)
        for (int i = 3; i < ROWS; i++) {
            for (int j = 0; j <= COLS - 4; j++) {
                if (board[i][j] != EMPTY &&
                    board[i][j] == board[i-1][j+1] &&
                    board[i][j] == board[i-2][j+2] &&
                    board[i][j] == board[i-3][j+3]) {
                    gameOver = true;
                    winner = board[i][j];
                    return;
                }
            }
        }

        // Check for draw
        bool isFull = true;
        for (int j = 0; j < COLS; j++) {
            if (board[ROWS-1][j] == EMPTY) {
                isFull = false;
                break;
            }
        }
        if (isFull) {
            gameOver = true;
        }
    }


    void play() {
                cout << "==============================================" << endl;
        cout << "           CONNECT FOUR - GAME RULES          " << endl;
        cout << "==============================================" << endl;
        cout << "1. The game is played on a 6-row, 7-column grid" << endl;
        cout << "2. Players take turns dropping their pieces" << endl;
        cout << "3. Saif Sir uses 'X' and Afnan uses 'O'" << endl;
        cout << "4. The first player to connect 4 pieces wins!" << endl;
        cout << "5. Pieces can be connected:" << endl;
        cout << "   - Horizontally" << endl;
        cout << "   - Vertically" << endl;
        cout << "   - Diagonally" << endl;
        cout << "6. If the board fills up completely, it's a draw" << endl;
        cout << "==============================================" << endl;
        cout << endl;

        cout << "Saif Sir: X, Afnan: O" << endl;

        char mode;
        cout << "Enter 'S' letter to start the game"<<endl;
        cin >> mode;

        if(mode!='S') exit(0);

        while (!gameOver) {
            printBoard();

            if (currentPlayer == PLAYER1) {
                int col;
                cout << "Saif Sir (X), enter column (1-7): ";
                cin >> col;
                makeMove(col - 1);
            } else {
                int col;
                cout << "Afnan (O), enter column (1-7): ";
                cin >> col;
                makeMove(col - 1);
            }

            if (gameOver) {
                printBoard();
                if (winner != EMPTY) {
                    string win;
                    if(winner==1) win="Saif Sir";
                    else win="Afnan";
                    cout << win << " wins!" << endl;
                } else {
                    cout << "It's a draw!" << endl;
                }
            }
        }
    }
};

int main() {
    ConnectFour game;
    game.play();
    return 0;
}
