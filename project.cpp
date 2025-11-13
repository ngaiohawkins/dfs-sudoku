//Ngaio Hawkins
//Note: Compile using C++11 otherwise you'll get an error
#include <iostream>
#include <vector>
#include <stack>
#include <cmath>
using namespace std;

bool DFS(vector<vector<int> >&, int);
bool checkNum(vector<vector<int> >&, int, int, int, int);
void printBoard(vector<vector<int> >&, int);

int main() {
    //Board with solution
    vector<vector<int> > board;
    int boardSize;
    board.push_back({0, 9, 1, 0, 0, 7, 0, 0, 5});
    board.push_back({0, 0, 7, 2, 5, 3, 1, 0, 4});
    board.push_back({0, 2, 0, 0, 4, 0, 7, 0, 8});
    board.push_back({6, 0, 5, 0, 0, 1, 0, 3, 0});
    board.push_back({3, 0, 0, 0, 8, 0, 5, 0, 9});
    board.push_back({9, 7, 0, 3, 2, 0, 0, 0, 0});
    board.push_back({2, 3, 0, 5, 0, 6, 0, 4, 0});
    board.push_back({0, 5, 0, 0, 0, 8, 2, 1, 0});
    board.push_back({0, 0, 6, 7, 0, 0, 8, 0, 0});

    boardSize = board.size();

    cout << "---Sudoku Solver---" << endl;
    cout << endl;
    cout << "Initial Board: " << endl;
    printBoard(board, boardSize);
    cout << endl;

    if (DFS(board, boardSize)) {
        cout << "Solved Board: " << endl;
        printBoard(board, boardSize);
    }
    else {
        cout << "There is no solution for this board." << endl;
    }
    cout << endl;

    cout << "-------------------------" << endl << endl;

    //Board with no solution
    vector<vector<int> > board2;
    board2.push_back({0, 9, 1, 0, 0, 7, 0, 0, 5});
    board2.push_back({0, 0, 7, 2, 5, 3, 1, 0, 4});
    board2.push_back({0, 2, 0, 0, 4, 0, 7, 0, 8});
    board2.push_back({6, 0, 5, 0, 0, 1, 0, 3, 0});
    board2.push_back({3, 0, 0, 0, 8, 0, 5, 0, 9});
    board2.push_back({9, 7, 0, 3, 2, 0, 0, 0, 0});
    board2.push_back({2, 3, 0, 5, 0, 6, 0, 4, 0});
    board2.push_back({0, 5, 0, 0, 6, 8, 2, 1, 0});
    board2.push_back({0, 0, 6, 7, 0, 0, 8, 0, 0});

    boardSize = board2.size();

    cout << "Initial Board: " << endl;
    printBoard(board2, boardSize);
    cout << endl;

    if (DFS(board2, boardSize)) {
        cout << "Solved Board: " << endl;
        printBoard(board2, boardSize);
    } else {
        cout << "There is no solution for this board." << endl;
    }

    return 0;
}

//DFS
bool DFS(vector<vector<int> >& board, int boardSize) {
    for (int x = 0; x < boardSize; x++) {
        for (int y = 0; y < boardSize; y++) {
            if (board[x][y] == 0) {
                for (int i = 1; i <= 9; i++) {
                    if (checkNum(board, x, y, boardSize, i)) {
                        board[x][y] = i;
                        if (DFS(board, boardSize)) {
                            return true;
                        }
                        board[x][y] = 0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}

//Check Number
bool checkNum(vector<vector<int> >& board, int row, int col, int boardSize, int num) {
    int squareSize = (int)sqrt(boardSize);
    int startRow = row - (row % squareSize);
    int startCol = col - (col % squareSize);

    for (int x = 0; x < boardSize; x++) {
        if (board[row][x] == num || board[x][col] == num) {
            return false;
        }
    }

    for (int x = 0; x < squareSize; x++) {
        for (int y = 0; y < squareSize; y++) {
            if (board[startRow + x][startCol + y] == num) {
                return false;
            }
        }
    }
    return true;
}

//Print
void printBoard(vector<vector<int> >& board, int boardSize) {
    for (int x = 0; x < boardSize; x++) {
        if ((x % (int)sqrt(boardSize)) == 0 && x != 0) {
            cout << "---------------------" << endl;
        }
        for (int y = 0; y < boardSize; y++) {
            if ((y % (int)sqrt(boardSize)) == 0 && y != 0) {
                cout << "| ";
            }
            cout << board[x][y] << " ";
        }
        cout << endl;
    }
}