#include <iostream>
#include <vector>
#include <limits>
using namespace std;

const char HUMAN = 'X';
const char COMPUTER = 'O';
const char EMPTY = '*';

// Show instructions for cell numbering
void showInstructions() {
    cout << "Choose a cell numbered from 1 to 9 as below:\n\n";
    cout << " 1 | 2 | 3 \n";
    cout << "-----------\n";
    cout << " 4 | 5 | 6 \n";
    cout << "-----------\n";
    cout << " 7 | 8 | 9 \n\n";
}

// Initialize board with *
void initializeBoard(vector<vector<char>>& board) {
    board = vector<vector<char>>(3, vector<char>(3, EMPTY));
}

// Print current board
void printBoard(const vector<vector<char>>& board) {
    cout << "\nCurrent board:\n";
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << " " << board[i][j] << " ";
            if (j < 2) cout << "|";
        }
        cout << "\n";
        if (i < 2) cout << "-----------\n";
    }
    cout << "\n";
}

// Check if any moves left
bool isMovesLeft(const vector<vector<char>>& board) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == EMPTY)
                return true;
    return false;
}

// Evaluate board: +10 if COMPUTER wins, -10 if HUMAN wins, 0 otherwise
int evaluate(const vector<vector<char>>& b) {
    // Rows
    for (int row = 0; row < 3; row++) {
        if (b[row][0] == b[row][1] && b[row][1] == b[row][2]) {
            if (b[row][0] == COMPUTER) return +10;
            else if (b[row][0] == HUMAN) return -10;
        }
    }
    // Cols
    for (int col = 0; col < 3; col++) {
        if (b[0][col] == b[1][col] && b[1][col] == b[2][col]) {
            if (b[0][col] == COMPUTER) return +10;
            else if (b[0][col] == HUMAN) return -10;
        }
    }
    // Diagonals
    if (b[0][0] == b[1][1] && b[1][1] == b[2][2]) {
        if (b[0][0] == COMPUTER) return +10;
        else if (b[0][0] == HUMAN) return -10;
    }
    if (b[0][2] == b[1][1] && b[1][1] == b[2][0]) {
        if (b[0][2] == COMPUTER) return +10;
        else if (b[0][2] == HUMAN) return -10;
    }
    return 0;
}

// Minimax algorithm
int minimax(vector<vector<char>>& board, int depth, bool isMax) {
    int score = evaluate(board);

    // If computer wins
    if (score == 10) return score - depth;

    // If human wins
    if (score == -10) return score + depth;

    // If no moves left
    if (!isMovesLeft(board)) return 0;

    if (isMax) {
        int best = numeric_limits<int>::min();
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = COMPUTER;
                    best = max(best, minimax(board, depth + 1, false));
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    } else {
        int best = numeric_limits<int>::max();
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = HUMAN;
                    best = min(best, minimax(board, depth + 1, true));
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    }
}

// Find best move for computer
pair<int,int> findBestMove(vector<vector<char>>& board) {
    int bestVal = numeric_limits<int>::min();
    pair<int,int> bestMove = {-1, -1};

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = COMPUTER;
                int moveVal = minimax(board, 0, false);
                board[i][j] = EMPTY;
                if (moveVal > bestVal) {
                    bestMove = {i, j};
                    bestVal = moveVal;
                }
            }
        }
    }
    return bestMove;
}

// Check if game is over
bool isGameOver(const vector<vector<char>>& board) {
    int score = evaluate(board);
    return (score == 10 || score == -10 || !isMovesLeft(board));
}

// Play one game and return result: 1 = Human win, -1 = Computer win, 0 = Draw
int playTicTacToe(bool humanStarts) {
    vector<vector<char>> board;
    initializeBoard(board);
    showInstructions();
    printBoard(board);

    bool humanTurn = humanStarts;
    while (!isGameOver(board)) {
        if (humanTurn) {
            cout << "Your turn (choose cell 1-9): ";
            int move;
            cin >> move;
            int x = (move - 1) / 3;
            int y = (move - 1) % 3;
            if (move < 1 || move > 9 || board[x][y] != EMPTY) {
                cout << "Invalid move, try again.\n";
                continue;
            }
            board[x][y] = HUMAN;
        } else {
            cout << "Computer's turn...\n";
            pair<int,int> best = findBestMove(board);
            board[best.first][best.second] = COMPUTER;
        }
        printBoard(board);
        humanTurn = !humanTurn;
    }

    int finalScore = evaluate(board);
    if (finalScore == 10) {
        cout << "Computer wins!\n";
        return -1;
    } else if (finalScore == -10) {
        cout << "You win!\n";
        return 1;
    } else {
        cout << "It's a draw!\n";
        return 0;
    }
}

int main() {
    cout << "Tic Tac Toe: Human (X) vs Computer (O)\n";

    int humanWins = 0, computerWins = 0, draws = 0;

    while (true) {
        cout << "\nDo you want to start first? (y/n) or (q to quit): ";
        char choice;
        cin >> choice;

        if (choice == 'q' || choice == 'Q') {
            cout << "\nFinal Scoreboard:\n";
            cout << "You: " << humanWins << " | Computer: " << computerWins << " | Draws: " << draws << "\n";
            cout << "Thanks for playing! Goodbye 👋\n";
            break;
        }

        bool humanStarts = (choice == 'y' || choice == 'Y');
        int result = playTicTacToe(humanStarts);

        if (result == 1) humanWins++;
        else if (result == -1) computerWins++;
        else draws++;

        cout << "\nScoreboard:\n";
        cout << "You: " << humanWins << " | Computer: " << computerWins << " | Draws: " << draws << "\n";
    }

    return 0;
}