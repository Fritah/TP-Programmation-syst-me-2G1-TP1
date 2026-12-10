#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define welcome_msg "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define prompt_start  "enseash"
#define prompt_end    " % "
#define exit_label    " [exit:"
#define signal_label  " [sign:"
#define time_sep      "|"
#define time_unit     "ms]"

#define status_end    "]"

#define exit_cmd    "exit"
#define bye_msg     "Bye bye\n"
#define prompt_msg  "enseash % "
#define max_msg_len 256
#define buffer_size 128
#define number_size   24
#define decimal_base  10
#define ms_per_sec    1000L
#define ns_per_ms     1000000L
#define no_status     (-1)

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
// Write a non-negative number in decimal, without printf
static void print_number(int value) {
	char digits[number_size];
    	int pos = number_size - 1;
    	digits[pos] = '\0';
    	do {
        	digits[--pos] = '0' + value % decimal_base;
        	value /= decimal_base;
    	} while (value > 0);
    	print_message(&digits[pos]);
}

// Show the prompt, with the end status of the previous command if any
static void print_prompt(int status,long duration_ms) {
	print_message(prompt_start);
    	if (status != no_status) {
        	if (WIFEXITED(status)) {
            		print_message(exit_label);
            		print_number(WEXITSTATUS(status));
        	} else if (WIFSIGNALED(status)) {
            		print_message(signal_label);
            		print_number(WTERMSIG(status));
        	}
        	print_message(time_sep);
       		print_number(duration_ms);
        	print_message(time_unit);
    	}
    print_message(prompt_end);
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
// Read the monotonic clock
static void get_time(struct timespec *now) {
    	if (clock_gettime(CLOCK_MONOTONIC, now) == -1) {
        	die("clock_gettime");
    	}
}
// Elapsed time between two instants, in milliseconds
static long elapsed_ms(const struct timespec *start, const struct timespec *end) {
    	return (end->tv_sec - start->tv_sec) * ms_per_sec
         	+ (end->tv_nsec - start->tv_nsec) / ns_per_ms;
}
// Run a command in a child process and wait for its end
static int execute_command(const char *command,long *duration_ms) {
    	int status;
	struct timespec start, end;

	get_time(&start);
	pid_t pid = fork();
    	if (pid == -1) {
        	die("fork");
    	}
    	if (pid == 0) {
        	execlp(command, command, (char *)NULL);
        	perror("execlp");       // Only reached if execlp failed
        	_exit(EXIT_FAILURE);
    	}
    	if (wait(&status) == -1) {
        	die("wait");
	}
	get_time(&end);
    	*duration_ms = elapsed_ms(&start, &end);
	return status;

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
	int status = no_status;
    	long duration_ms=0;

	print_message(welcome_msg);

    	while (1) {
	       	print_prompt(status,duration_ms);
        	if (!read_command(command) || is_exit_command(command)) {
         		quit_shell();
        	}
        	if (command[0] == '\0') {  //show the prompt again
            		continue;
        	}
        	status=execute_command(command,&duration_ms);
	}


}
