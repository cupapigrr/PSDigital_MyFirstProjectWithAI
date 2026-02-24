#include <iostream>
#include <vector>
#include <string>
#include <unistd.h>
#include <ctime>
#include "../Engine/API/ps_api.h"

using namespace std;

// Konfigurasi Game
const int WIDTH = 40;
const int GROUND = 5;
bool isJumping = false;
int jumpCounter = 0;
int score = 0;
int highScore = 0;
int gameSpeed = 80000; // 80ms awal

struct Obstacle {
    int x;
};

void draw_game(int playerY, const vector<Obstacle>& obs) {
    string frame = "\033[2J\033[H"; // Clear screen
    frame += "=== MUNYENYO RUN (ARCADE) ===\n";
    frame += "Score: " + to_string(score) + " | High: " + to_string(highScore) + "\n";
    frame += "----------------------------------------\n\n";

    vector<string> screen(8, string(WIDTH, ' '));

    // Gambar Player (@)
    screen[playerY][5] = '@';

    // Gambar Obstacles (#)
    for (const auto& o : obs) {
        if (o.x >= 0 && o.x < WIDTH) {
            screen[GROUND][o.x] = '#';
        }
    }

    // Render ke Frame String
    for (int i = 0; i < 8; i++) {
        frame += screen[i] + "\n";
    }
    frame += "========================================\n";
    frame += " [W] JUMP | [Q] QUIT TO DASHBOARD\n";
    
    cout << frame << flush;
}

int main() {
    srand(time(0));
    init_controller();
    
    while (true) { // Global Loop buat Restart
        int playerY = GROUND;
        vector<Obstacle> obstacles;
        score = 0;
        gameSpeed = 80000;
        bool dead = false;
        int spawnTimer = 0;

        while (!dead) {
            // 1. Input Handling
            char in = get_input();
            if (in == 'q') { reset_terminal(); return 0; }
            if (in == JOY_W && !isJumping) {
                isJumping = true;
                jumpCounter = 0;
            }

            // 2. Physics & Logic
            if (isJumping) {
                if (jumpCounter < 3) playerY = GROUND - 2; // Naik
                else if (jumpCounter < 6) playerY = GROUND - 1; // Turun
                else {
                    playerY = GROUND;
                    isJumping = false;
                }
                jumpCounter++;
            }

            // Spawn Obstacle
            if (spawnTimer <= 0) {
                obstacles.push_back({WIDTH - 1});
                spawnTimer = 15 + (rand() % 15); // Random jarak
            }
            spawnTimer--;

            // Move Obstacles & Collision Check
            for (int i = 0; i < obstacles.size(); i++) {
                obstacles[i].x--;
                
                // Cek Tabrakan
                if (obstacles[i].x == 5 && playerY == GROUND) {
                    dead = true;
                }

                // Hapus yang lewat layar & tambah skor
                if (obstacles[i].x < 0) {
                    obstacles.erase(obstacles.begin() + i);
                    score++;
                    if (score > highScore) highScore = score;
                    // Makin lama makin kenceng
                    if (gameSpeed > 30000) gameSpeed -= 500;
                }
            }

            // 3. Render
            draw_game(playerY, obstacles);
            usleep(gameSpeed);
        }

        // Game Over Screen
        cout << "\n\033[1;31m   DIED! FINAL SCORE: " << score << "\033[0m" << endl;
        cout << "   Press \033[1;32m'O'\033[0m to Retry or \033[1;31m'P'\033[0m to Exit" << endl;
        
        while(true) {
            char choice = get_input();
            if (choice == BTN_O) break; // Restart game loop
            if (choice == BTN_P) { reset_terminal(); return 0; }
        }
    }

    return 0;
}
