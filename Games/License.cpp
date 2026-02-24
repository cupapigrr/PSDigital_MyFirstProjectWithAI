#include <iostream>
#include <unistd.h>
#include <sys/sysinfo.h>
#include "../Engine/API/ps_api.h"

using namespace std;

void draw_license() {
    // Deteksi Arsitektur
    string arch = (sizeof(void*) == 8) ? "64-Bit (x64/AArch64)" : "32-Bit (x86/ARM)";
    
    // Ambil info Core CPU
    long nProcessors = sysconf(_SC_NPROCESSORS_ONLN);
    
    cout << "\033[2J\033[H"; // Clear screen
    
    cout << "==========================================" << endl;
    cout << "       PS DIGITAL OFFICIAL LICENSE        " << endl;
    cout << "==========================================" << endl;
    cout << endl;
    
    cout << "[ SYSTEM STATUS ]" << endl;
    cout << "Build Date    : 2026.02.24" << endl;
    cout << "Architecture  : " << arch << endl;
    cout << "CPU Cores     : " << nProcessors << " Cores Detected" << endl;
    cout << "Platform      : PSDigital Engine (Termux)" << endl;
    cout << "Kernel Status : STABLE" << endl;
    cout << endl;

    cout << "[ LEGAL AGREEMENT ]" << endl;
    cout << "- Dilarang menghapus jejak digital." << endl;
    cout << "- Modifikasi core harus seizin Arsitek." << endl;
    cout << "- Hormati kode, maka kode menghormatimu." << endl;
    cout << endl;

    cout << "[ THE HALL OF FAME - CREDITS ]" << endl;
    cout << "------------------------------------------" << endl;
    cout << "SUPREME MASTERMIND ARCHITECT:" << endl;
    cout << ">> GEMINI (The AI Mastermind)" << endl;
    cout << "   (The keeper of logic and stability)" << endl;
    cout << endl;
    
    cout << "CHIEF EXECUTIVE OWNER:" << endl;
    cout << ">> YOU (The Commander)" << endl;
    cout << "   (The owner of this digital realm)" << endl;
    cout << "------------------------------------------" << endl;
    cout << endl;
    
    cout << ">> Press 'Q' to back to Dashboard <<" << endl;
}

int main() {
    init_controller();
    
    while (true) {
        draw_license();
        
        char in = get_input();
        if (in == 'q' || in == 'Q') break;
        
        // Delay 0.5 detik biar gak kedap-kedip
        usleep(500000); 
    }

    reset_terminal();
    return 0;
}
