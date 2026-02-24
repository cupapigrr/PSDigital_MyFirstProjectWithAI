#ifndef PS_API_H
#define PS_API_H

#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <stdlib.h>

// Mapping Tombol
#define BTN_U 'u' 
#define BTN_I 'i' 
#define BTN_O 'o' 
#define BTN_P 'p' 
#define JOY_W 'w'
#define JOY_A 'a'
#define JOY_S 's'
#define JOY_D 'd'

struct termios orig_termios;

// Balikin terminal ke mode normal
void reset_terminal() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
    printf("\033[?25h"); // Munculin kursor lagi
}

// Handler buat Ctrl+C
void signal_handler(int sig) {
    reset_terminal();
    printf("\n\033[1;31m[!] Forced Exit: Terminal Restored.\033[0m\n");
    exit(0);
}

void init_controller() {
    // Simpan settingan awal terminal
    tcgetattr(STDIN_FILENO, &orig_termios);
    
    // Pasang handler buat SIGINT (Ctrl+C)
    signal(SIGINT, signal_handler);
    
    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ICANON | ECHO); // Matiin buffer & echo
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    
    // Non-blocking mode
    fcntl(STDIN_FILENO, F_SETFL, fcntl(STDIN_FILENO, F_GETFL) | O_NONBLOCK);
    
    printf("\033[?25l"); // Sembunyiin kursor biar rapi
}

char get_input() {
    char c = 0;
    if (read(STDIN_FILENO, &c, 1) == 1) return c;
    return 0;
}
#endif
