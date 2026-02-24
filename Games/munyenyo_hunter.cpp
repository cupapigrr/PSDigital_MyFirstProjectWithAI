#include <iostream>
#include <vector>
#include <ctime>
#include "../Engine/API/ps_api.h" // Tarik API sakti kita

using namespace std;

// Koordinat
int playerX = 5, playerY = 5;
int mX = 15, mY = 8;
int score = 0;
string msg = "TANGKAP MUNYENYO!";

void draw_game() {
    string frame = "\033[2J\033[H";
    frame += "\033[1;32m SCORE: " + to_string(score) + " | " + msg + "\033[0m\n";
    frame += "╔════════════════════════════════════╗\n";
    
    for (int y = 0; y < 15; y++) {
        frame += "║";
        for (int x = 0; x < 36; x++) {
            if (x == playerX && y == playerY) frame += "\033[1;36m@\033[0m"; // Player
            else if (x == mX && y == mY) frame += "\033[1;31mM\033[0m";      // Munyenyo
            else frame += " ";
        }
        frame += "║\n";
    }
    
    frame += "╚════════════════════════════════════╝\n";
    frame += "[WASD] Gerak | [P/U] Tangkap | [Q] Exit\n";
    cout << frame << flush;
}

int main() {
    init_controller();
    srand(time(NULL));

    bool play = true;
    while (play) {
        draw_game();
        char in = get_input();
        
        if (in != 0) {
            switch (in) {
                case JOY_W: if (playerY > 0) playerY--; break;
                case JOY_S: if (playerY < 14) playerY++; break;
                case JOY_A: if (playerX > 0) playerX--; break;
                case JOY_D: if (playerX < 35) playerX++; break;
                
                // Tombol Tangkap (P atau U)
                case BTN_P: 
                case BTN_U:
                    if (playerX == mX && playerY == mY) {
                        score += 10;
                        msg = "YAP! KENA LU MUNYENYO!";
                        mX = rand() % 35;
                        mY = rand() % 14;
                    } else {
                        msg = "YAP... MELESET Gobl**...";
                    }
                    break;
                    
                case 'q': play = false; break;
            }
        }
        usleep(30000);
    }

    reset_terminal();
    return 0;
}
