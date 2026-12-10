#include <unistd.h>
#include <string.h>
#include <stdlib.h>

#define welcome "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define msg  "enseash % \n"
#define max_len 256

int main(void) {
    //stdout_fileno allows to write in the terminal
    write(STDOUT_FILENO, welcome, strnlen(welcome, max_len));
    write(STDOUT_FILENO, msg, strnlen(msg,max_len));
    return EXIT_SUCCESS;
}