#include <iostream>
#include <vector>
#include <ctime>
#include <deque>
#include "../Engine/API/ps_api.h"

using namespace std;

char board[3][3] = { {' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '} };
int cursorX = 1, cursorY = 1;
char turn = 'X';
string message = "";
bool gameOver = false;
int gameMode = 0; 
bool cheatActive = false;
deque<char> inputBuffer; // Buat nampung combo

bool check(char p) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == p && board[i][1] == p && board[i][2] == p) return true;
        if (board[0][i] == p && board[1][i] == p && board[2][i] == p) return true;
    }
    if (board[0][0] == p && board[1][1] == p && board[2][2] == p) return true;
    if (board[0][2] == p && board[1][1] == p && board[2][0] == p) return true;
    return false;
}

void check_game_state() {
    if (check('X')) { gameOver = true; message = "PLAYER X WINS!"; }
    else if (check('O')) { gameOver = true; message = "PLAYER O WINS!"; }
    else {
        bool full = true;
        for(int i=0; i<3; i++) for(int j=0; j<3; j++) if(board[i][j] == ' ') full = false;
        if (full) { gameOver = true; message = "GAME DRAW!"; }
    }
}

void bot_move() {
    if (gameOver) return;
    for(int i=0; i<3; i++) {
        for(int j=0; j<3; j++) {
            if(board[i][j] == ' ') {
                board[i][j] = 'O';
                if(check('O')) { check_game_state(); return; }
                board[i][j] = ' ';
            }
        }
    }
    for(int i=0; i<3; i++) {
        for(int j=0; j<3; j++) {
            if(board[i][j] == ' ') {
                board[i][j] = 'X';
                if(check('X')) { board[i][j] = 'O'; turn = 'X'; check_game_state(); return; }
                board[i][j] = ' ';
            }
        }
    }
    int r, c;
    do { r = rand() % 3; c = rand() % 3; } while (board[r][c] != ' ');
    board[r][c] = 'O';
    check_game_state();
    if (!gameOver) turn = 'X';
}

void draw_frame() {
    string frame = "\033[2J\033[H";
    frame += "\033[1;37m      TIC TAC TOE PRO + CHEAT\033[0m\n";
    frame += "\033[1;34m══════════════════════════════\033[0m\n\n";

    if (gameMode == 0) {
        frame += "       SELECT GAME MODE:\n\n";
        frame += "   \033[1;32m[U] VS BOT (NORMAL)\033[0m\n";
        frame += "   \033[1;33m[I] 2 PLAYER MODE\033[0m\n";
    } else {
        if(cheatActive) frame += "\033[1;31m  [ CHEAT: DOUBLE TURN ON ]\033[0m\n";
        for (int i = 0; i < 3; i++) {
            frame += "\t  ";
            for (int j = 0; j < 3; j++) {
                if (cursorX == j && cursorY == i && !gameOver && (gameMode == 2 || turn == 'X')) {
                    frame += "\033[1;32m["; 
                    frame += (board[i][j] == ' ' ? '@' : board[i][j]);
                    frame += "]\033[0m";
                } else {
                    frame += "["; frame += board[i][j]; frame += "]";
                }
                if (j < 2) frame += "───";
            }
            frame += "\n";
            if (i < 2) frame += "\t   │     │     │\n";
        }
        frame += "\n\033[1;36m STATUS: " + (message == "" ? (turn == 'X' ? "X TURN" : "O TURN") : message) + "\033[0m\n";
        frame += "\n [WASD]: Move | [P]: Place | [Q]: Quit\n";
    }
    cout << frame << flush;
}

int main() {
    srand(time(0));
    init_controller();
    int movesLeftThisTurn = 1;
    
    while (true) {
        draw_frame();
        if (gameOver) { sleep(3); break; }

        char in = get_input();
        if (in == 'q') break;

        if (in != 0) {
            // Masukin input ke buffer buat cek cheat
            inputBuffer.push_back(in);
            if(inputBuffer.size() > 4) inputBuffer.pop_front();

            // Cek Kombo: U + U + P + O
            if(inputBuffer.size() == 4 && 
               inputBuffer[0] == BTN_U && inputBuffer[1] == BTN_U && 
               inputBuffer[2] == BTN_P && inputBuffer[3] == BTN_O) {
                cheatActive = true;
            }
        }

        if (gameMode == 0) {
            if (in == BTN_U) gameMode = 1;
            else if (in == BTN_I) gameMode = 2;
        } else {
            if (turn == 'X' || gameMode == 2) {
                switch (in) {
                    case JOY_W: if (cursorY > 0) cursorY--; break;
                    case JOY_S: if (cursorY < 2) cursorY++; break;
                    case JOY_A: if (cursorX > 0) cursorX--; break;
                    case JOY_D: if (cursorX < 2) cursorX++; break;
                    case BTN_P:
                        if (board[cursorY][cursorX] == ' ') {
                            board[cursorY][cursorX] = turn;
                            check_game_state();
                            
                            if (!gameOver) {
                                // Logic Cheat: Double Turn
                                if(cheatActive && movesLeftThisTurn < 2) {
                                    movesLeftThisTurn++;
                                    // Gak ganti turn dulu
                                } else {
                                    movesLeftThisTurn = 1;
                                    turn = (turn == 'X' ? 'O' : 'X');
                                    if (gameMode == 1) {
                                        draw_frame();
                                        usleep(600000); 
                                        bot_move();
                                    }
                                }
                            }
                        }
                        break;
                }
            }
        }
        usleep(30000);
    }
    reset_terminal();
    return 0;
}
