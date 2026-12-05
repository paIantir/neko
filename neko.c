#include <unistd.h> 
#include <termios.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdio.h>

struct termios orig_termios;

void disableRawMode() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios); // the TCSAFLUSH arg specifies when the change happens
}

void enableRawMode() {
    tcgetattr(STDIN_FILENO, &orig_termios);
    atexit(disableRawMode);
    struct termios raw = orig_termios; 
    raw.c_iflag &= ~(IXON | ICRNL);
    raw.c_lflag  &= ~(ECHO | ICANON | IEXTEN | ISIG); // required flags for ctrl + m,v,s,q,c,z
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

int main() {
    enableRawMode();

    char c;
    while (read(STDIN_FILENO, &c, 1)== 1 && c != 'q') {
        if (iscntrl(c)) {
            printf("%d\n", c);
        } else {
            printf("%d ('%c')\n",c ,c);
        }
    }
    
    
    return 0;
}