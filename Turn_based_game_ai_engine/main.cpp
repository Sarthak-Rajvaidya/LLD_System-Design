
#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>

using namespace std;

// =====================================================
// 1. GAME RESULT
// Represents the current result/status of the game.
// =====================================================

enum class GameStatus {
    IN_PROGRESS,
    PLAYER_WON,
    DRAW
};

class GameResult {
public:
    GameStatus status;
    char winner;

    GameResult(GameStatus s = GameStatus::IN_PROGRESS,
               char w = ' ')
        : status(s), winner(w) {
    }
};


// =====================================================
// 2. PLAYER
// Represents a player participating in the game.
// =====================================================

class Player {
public:
    string name;
    char symbol;
    bool isAI;

    Player(string n, char s, bool ai = false)
        : name(n), symbol(s), isAI(ai) {
    }
};


// =====================================================
// 3. MOVE
// Represents a move made by a player.
// =====================================================

class Move {
public:
    int row;
    int col;

    Move(int r, int c) : row(r), col(c) {
    }
};


// =====================================================
// 4. BOARD
// Maintains the 3x3 Tic-Tac-Toe board.
// =====================================================

class Board {
private:
    vector<vector<char>> cells;

public:

    // Initialize an empty 3x3 board.
    Board() {
        cells = vector<vector<char>>(3, vector<char>(3, ' '));
    }

    // Check whether a position is within board boundaries.
    bool isInside(int row, int col) const {
        return row >= 0 && row < 3 &&
               col >= 0 && col < 3;
    }

    // Check whether a cell is empty.
    bool isEmpty(int row, int col) const {
        return isInside(row, col) && cells[row][col] == ' ';
    }

    // Place a player's symbol on the board.
    bool placeMove(const Move& move, char symbol) {
        if (!isEmpty(move.row, move.col)) {
            return false;
        }

        cells[move.row][move.col] = symbol;
        return true;
    }

    // Remove a move. Used internally by Minimax.
    void undoMove(int row, int col) {
        cells[row][col] = ' ';
    }

    // Get the value of a cell.
    char getCell(int row, int col) const {
        return cells[row][col];
    }

    // Display the current board.
    void display() const {
        cout << "\n";

        for (int i = 0; i < 3; i++) {
            cout << " ";

            for (int j = 0; j < 3; j++) {
                cout << cells[i][j];

                if (j < 2) {
                    cout << " | ";
                }
            }

            cout << endl;

            if (i < 2) {
                cout << "---+---+---" << endl;
            }
        }

        cout << endl;
    }

    // Check whether all cells are occupied.
    bool isFull() const {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (cells[i][j] == ' ') {
                    return false;
                }
            }
        }

        return true;
    }
};


// =====================================================
// 5. GAME ENGINE: TIC-TAC-TOE
// Controls game flow, moves, turns and game results.
// =====================================================

class TicTacToe {
private:
    Board board;
    Player player1;
    Player player2;

    int currentPlayer;

public:

    // Initialize players and starting turn.
    TicTacToe()
        : player1("Human", 'X', false),
          player2("AI", 'O', true),
          currentPlayer(0) {
    }

    // Get the current player.
    Player& getCurrentPlayer() {
        if (currentPlayer == 0) {
            return player1;
        }

        return player2;
    }

    // Switch between players.
    void switchTurn() {
        currentPlayer = 1 - currentPlayer;
    }

    // Check whether a player has won.
    bool hasWon(const Board& b, char symbol) const {

        // Check rows.
        for (int i = 0; i < 3; i++) {
            if (b.getCell(i, 0) == symbol &&
                b.getCell(i, 1) == symbol &&
                b.getCell(i, 2) == symbol) {
                return true;
            }
        }

        // Check columns.
        for (int j = 0; j < 3; j++) {
            if (b.getCell(0, j) == symbol &&
                b.getCell(1, j) == symbol &&
                b.getCell(2, j) == symbol) {
                return true;
            }
        }

        // Check first diagonal.
        if (b.getCell(0, 0) == symbol &&
            b.getCell(1, 1) == symbol &&
            b.getCell(2, 2) == symbol) {
            return true;
        }

        // Check second diagonal.
        if (b.getCell(0, 2) == symbol &&
            b.getCell(1, 1) == symbol &&
            b.getCell(2, 0) == symbol) {
            return true;
        }

        return false;
    }

    // Determine the current game result.
    GameResult isComplete(const Board& b) const {

        if (hasWon(b, 'X')) {
            return GameResult(GameStatus::PLAYER_WON, 'X');
        }

        if (hasWon(b, 'O')) {
            return GameResult(GameStatus::PLAYER_WON, 'O');
        }

        if (b.isFull()) {
            return GameResult(GameStatus::DRAW);
        }

        return GameResult(GameStatus::IN_PROGRESS);
    }

    // Validate and execute a player's move.
    bool makeMove(const Move& move) {

        Player& player = getCurrentPlayer();

        if (!board.placeMove(move, player.symbol)) {
            cout << "Invalid move! Try again.\n";
            return false;
        }

        return true;
    }

    // =================================================
    // 6. MINIMAX AI
    // AI evaluates possible future board states.
    // =================================================

    int minimax(Board& b, bool isMaximizing) {

        if (hasWon(b, 'O')) {
            return 10;
        }

        if (hasWon(b, 'X')) {
            return -10;
        }

        if (b.isFull()) {
            return 0;
        }

        if (isMaximizing) {

            int bestScore = numeric_limits<int>::min();

            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {

                    if (b.isEmpty(i, j)) {

                        b.placeMove(Move(i, j), 'O');

                        int score = minimax(b, false);

                        b.undoMove(i, j);

                        bestScore = max(bestScore, score);
                    }
                }
            }

            return bestScore;
        }
        else {

            int bestScore = numeric_limits<int>::max();

            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {

                    if (b.isEmpty(i, j)) {

                        b.placeMove(Move(i, j), 'X');

                        int score = minimax(b, true);

                        b.undoMove(i, j);

                        bestScore = min(bestScore, score);
                    }
                }
            }

            return bestScore;
        }
    }

    // Find the best move for AI.
    Move getBestMove() {

        int bestScore = numeric_limits<int>::min();

        Move bestMove(-1, -1);

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {

                if (board.isEmpty(i, j)) {

                    board.placeMove(Move(i, j), 'O');

                    int score = minimax(board, false);

                    board.undoMove(i, j);

                    if (score > bestScore) {
                        bestScore = score;
                        bestMove = Move(i, j);
                    }
                }
            }
        }

        return bestMove;
    }

    // =================================================
    // 7. START GAME
    // Controls the main game loop.
    // =================================================

    void start() {

        cout << "\n===== TIC TAC TOE GAME =====\n";
        cout << "Human: X | AI: O\n";
        cout << "Enter row and column between 1 and 3.\n";

        while (true) {

            board.display();

            Player& player = getCurrentPlayer();

            cout << player.name << "'s turn (" 
                 << player.symbol << ")\n";

            if (player.isAI) {

                cout << "AI is thinking...\n";

                Move aiMove = getBestMove();

                makeMove(aiMove);

                cout << "AI selected row "
                     << aiMove.row + 1
                     << ", column "
                     << aiMove.col + 1 << endl;
            }
            else {

                int row, col;

                cout << "Enter row and column: ";

                if (!(cin >> row >> col)) {
                    cout << "Invalid input. Exiting game.\n";
                    return;
                }

                if (row < 1 || row > 3 ||
                    col < 1 || col > 3) {
                    cout << "Enter values between 1 and 3.\n";
                    continue;
                }

                if (!makeMove(Move(row - 1, col - 1))) {
                    continue;
                }
            }

            // Check whether game has finished.
            GameResult result = isComplete(board);

            if (result.status == GameStatus::PLAYER_WON) {

                board.display();

                if (result.winner == 'X') {
                    cout << "Congratulations! Human wins!\n";
                }
                else {
                    cout << "AI wins! Better luck next time.\n";
                }

                break;
            }

            if (result.status == GameStatus::DRAW) {

                board.display();

                cout << "Game ended in a draw!\n";

                break;
            }

            switchTurn();
        }
    }
};


// =====================================================
// 8. MAIN FUNCTION
// Program execution starts here.
// =====================================================

int main() {

    TicTacToe game;

    game.start();

    return 0;
}
