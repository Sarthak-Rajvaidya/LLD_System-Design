
#include <iostream>
#include <string>
#include <vector>
using namespace std;


// ==========================================
// 1. BOARD CLASS
// Represents the Tic-Tac-Toe game board.
// ==========================================

class Board {
public:
    vector<vector<char>> cells;

    Board() {
        cells = vector<vector<char>>(3, vector<char>(3, ' '));
    }
};


// ==========================================
// 2. PLAYER CLASS
// Represents a player in the game.
// ==========================================

class Player {
public:
    string name;
    char symbol;

    Player(string n, char s) {
        name = n;
        symbol = s;
    }
};


// ==========================================
// 3. MOVE CLASS
// Represents a player's move.
// ==========================================

class Move {
public:
    int row;
    int col;

    Move(int r, int c) {
        row = r;
        col = c;
    }
};


// ==========================================
// 4. GAME RESULT CLASS
// Represents the result of the game.
// ==========================================

class GameResult {
public:
    bool isComplete;
    char winner;

    GameResult(bool complete, char w) {
        isComplete = complete;
        winner = w;
    }
};


// ==========================================
// 5. START FUNCTION
// Initializes and returns a new game board.
// ==========================================

Board start() {
    return Board();
}


// ==========================================
// 6. MOVE FUNCTION
// Places the player's symbol on the board.
// ==========================================

void move(Board& board, Player& player, const Move& m) {

    if (m.row < 0 || m.row >= 3 ||
        m.col < 0 || m.col >= 3) {
        cout << "Invalid position!" << endl;
        return;
    }

    if (board.cells[m.row][m.col] != ' ') {
        cout << "Cell already occupied!" << endl;
        return;
    }

    board.cells[m.row][m.col] = player.symbol;
}


// ==========================================
// 7. GAME COMPLETION FUNCTION
// Checks rows, columns and diagonals.
// ==========================================

GameResult iscomplete(const Board& board) {

    // Check rows
    for (int i = 0; i < 3; i++) {

        if (board.cells[i][0] != ' ' &&
            board.cells[i][0] == board.cells[i][1] &&
            board.cells[i][1] == board.cells[i][2]) {

            return GameResult(true, board.cells[i][0]);
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {

        if (board.cells[0][j] != ' ' &&
            board.cells[0][j] == board.cells[1][j] &&
            board.cells[1][j] == board.cells[2][j]) {

            return GameResult(true, board.cells[0][j]);
        }
    }

    // Check first diagonal
    if (board.cells[0][0] != ' ' &&
        board.cells[0][0] == board.cells[1][1] &&
        board.cells[1][1] == board.cells[2][2]) {

        return GameResult(true, board.cells[0][0]);
    }

    // Check second diagonal
    if (board.cells[0][2] != ' ' &&
        board.cells[0][2] == board.cells[1][1] &&
        board.cells[1][1] == board.cells[2][0]) {

        return GameResult(true, board.cells[0][2]);
    }

    // Check draw
    bool full = true;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board.cells[i][j] == ' ') {
                full = false;
            }
        }
    }

    if (full) {
        return GameResult(true, 'D');
    }

    // Game is still running
    return GameResult(false, ' ');
}


// ==========================================
// 8. DISPLAY FUNCTION
// Displays the current board.
// ==========================================

void display(const Board& board) {

    cout << "\n";

    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 3; j++) {

            cout << " " << board.cells[i][j];

            if (j < 2) {
                cout << " |";
            }
        }

        cout << endl;

        if (i < 2) {
            cout << "---+---+---" << endl;
        }
    }

    cout << endl;
}


// ==========================================
// 9. MAIN FUNCTION
// Controls the basic game execution.
// ==========================================

int main() {

    Board board = start();

    Player player1("Player 1", 'X');
    Player player2("Player 2", 'O');

    Player* currentPlayer = &player1;

    while (true) {

        display(board);

        cout << currentPlayer->name
             << " (" << currentPlayer->symbol << ")"
             << ", enter row and column (1-3): ";

        int row, col;

        if (!(cin >> row >> col)) {
            cout << "Invalid input. Exiting game." << endl;
            break;
        }

        Move m(row - 1, col - 1);

        move(board, *currentPlayer, m);

        GameResult result = iscomplete(board);

        if (result.isComplete) {

            display(board);

            if (result.winner == 'D') {
                cout << "Game ended in a draw!" << endl;
            }
            else {
                cout << "Winner: " << result.winner << endl;
            }

            break;
        }

        // Switch player after a successful move.
        if (board.cells[row - 1][col - 1] != ' ') {
            currentPlayer =
                (currentPlayer == &player1) ? &player2 : &player1;
        }
    }

    return 0;
}
