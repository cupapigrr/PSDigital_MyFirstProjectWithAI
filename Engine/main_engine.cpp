#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>
#include <algorithm>
#include <cstdio>
#include <memory>
#include <stdexcept>
#include "API/ps_api.h"

using namespace std;

// Fungsi sakti: Nanya langsung ke Linux buat nyari file .cpp di folder Games
vector<string> get_game_list() {
    vector<string> games;
    char buffer[128];
    // Ambil path absolut biar gak bingung posisi
    string cmd = "ls ~/PSDigital/Games/*.cpp 2>/dev/null";
    unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd.c_str(), "r"), pclose);
    
    if (pipe) {
        while (fgets(buffer, sizeof(buffer), pipe.get()) != nullptr) {
            string line = buffer;
            if (!line.empty() && line[line.length()-1] == '\n') line.erase(line.length()-1);
            
            // Ambil nama filenya aja buat ditampilin di menu
            size_t pos = line.find_last_of("/");
            if (pos != string::npos) line = line.substr(pos + 1);
            
            if(!line.empty()) games.push_back(line);
        }
    }
    return games;
}

void play_intro() {
    string frames[] = {"[P]", "[PS]", "[PS D]", "[PS DIGI]", "[PS DIGITAL]"};
    for(string f : frames) {
        cout << "\033[2J\033[H\n\n\n\t\t\033[1;36m" << f << "\033[0m" << endl;
        usleep(100000);
    }
    sleep(1);
}

int main() {
    init_controller();
    play_intro();

    int selected = 0;
    while(true) {
        vector<string> games = get_game_list();
        sort(games.begin(), games.end());
        
        cout << "\033[2J\033[H";
        cout << "\033[1;35m╔════════════════════════════════════╗\033[0m" << endl;
        cout << "\033[1;35m║         PS DIGITAL DASHBOARD       ║\033[0m" << endl;
        cout << "\033[1;35m╚════════════════════════════════════╝\033[0m" << endl;
        
        if(games.empty()) {
            cout << "\n  \033[1;31m[!] NO GAMES FOUND IN /Games\033[0m" << endl;
            cout << "  Please put .cpp files in ~/PSDigital/Games/" << endl;
        } else {
            cout << " Select Game and Press \033[1;32m'O'\033[0m to Play:\n" << endl;
            if(selected >= (int)games.size()) selected = 0;
            
            for(int i = 0; i < (int)games.size(); i++) {
                if(i == selected) cout << " \033[1;33m > " << games[i] << " < \033[0m" << endl;
                else cout << "   " << games[i] << endl;
            }
        }

        cout << "\n\033[1;34m──────────────────────────────────────\033[0m" << endl;
        cout << " [W/S]: Navigate | [O]: Launch | [Q]: Exit" << endl;

        char in = get_input();
        if(in == 'q') break;
        if(in == JOY_W && selected > 0) selected--;
        if(in == JOY_S && selected < (int)games.size() - 1) selected++;
        
        if(in == BTN_O && !games.empty()) {
            string raw_file = games[selected];
            string exec_name = raw_file.substr(0, raw_file.find_last_of("."));
            
            reset_terminal();
            cout << "\033[2J\033[H\n\n Launching " << exec_name << "...\n" << endl;
            
            // Compile & Run pake path absolut biar gak error
            string compile_cmd = "g++ ~/PSDigital/Games/" + raw_file + " -o ~/PSDigital/" + exec_name;
            system(compile_cmd.c_str());
            
            string run_cmd = "~/PSDigital/" + exec_name;
            system(run_cmd.c_str());
            
            init_controller(); // Balik ke dashboard
        }
        usleep(50000);
    }

    reset_terminal();
    return 0;
}
