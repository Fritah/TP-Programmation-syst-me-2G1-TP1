#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define welcome_msg "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define exit_cmd    "exit"
#define bye_msg     "Bye bye\n"
#define prompt_msg  "enseash % "
#define max_msg_len 256
#define buffer_size 128

// Report a failed system call and stop the shell
static void die(const char *context) {
	perror(context);
	exit(EXIT_FAILURE);
}

static void print_message(const char *msg) {
	if (write(STDOUT_FILENO, msg, strnlen(msg, max_msg_len)) == -1) {
		die("write");
    	}
}

// Fill buffer with the typed command (without \n).
// Returns 0 on end of input (Ctrl+D)

static int read_command(char *buffer) {
	ssize_t nb_read = read(STDIN_FILENO, buffer, buffer_size - 1);
	if (nb_read == -1) {
		die("read");
    	}
    	if (nb_read == 0) {
      		return 0;
    	}
    	if (buffer[nb_read - 1] == '\n') {
        	nb_read--;
    	}
    	buffer[nb_read] = '\0';
    	return 1;
}

// Run a command in a child process and wait for its end
static void execute_command(const char *command) {
    	pid_t pid = fork();
    	if (pid == -1) {
        	die("fork");
    	}
    	if (pid == 0) {
        	execlp(command, command, (char *)NULL);
        	perror("execlp");       // Only reached if execlp failed
        	_exit(EXIT_FAILURE);
    	}
    	if (wait(NULL) == -1) {
        	die("wait");
    	}
}
// Return 1 if typed command is exit
static int is_exit_command(const char *command) {
    return strncmp(command, exit_cmd, buffer_size) == 0;
}

static void quit_shell(void) {
    print_message(bye_msg);
    exit(EXIT_SUCCESS);
}


int main(void) {
    	char command[buffer_size];

    	print_message(welcome_msg);

    	while (1) {
        	print_message(prompt_msg);
        	if (!read_command(command) || is_exit_command(command)) {
         		quit_shell();
        	}
        	if (command[0] == '\0') {  //show the prompt again
            		continue;
        	}
        	execute_command(command);
}




}
