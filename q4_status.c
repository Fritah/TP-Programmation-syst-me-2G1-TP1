	#include <stdlib.h>
	#include <stdio.h>
	#include <string.h>
	#include <unistd.h>

	#include <sys/wait.h>
	
	#define welcome_msg "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
	#define prompt_start  "enseash"
	#define exit_cmd    "exit"
	#define bye_msg     "Bye bye\n"
	#define max_msg_len 256
	#define buffer_size 128


	#define prompt_end    " % " //fin du message
	#define exit_label    " [exit:"
	#define signal_label  " [sign:"
	#define status_end    "]"
	#define number_size   12 //taille du tableau (digits) 12 car pr un int de 32bits on a max 10 chiffres
	#define decimal_base  10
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

	// Write a non-negative number in decimal
	static void print_number(int value) {

		char digits[number_size]; //tableau de 12 cases
	    	int pos = number_size - 1; //end of the list (pos=11)

	    	digits[pos] = '\0'; 

	    	do { //writing right to left
	        	digits[--pos] = '0' + value % decimal_base; //prend le chiffre des unités de value 
	        	value /= decimal_base; //supprime le chiffre des unités de value (partie entiere de la division par 10)
	    	} while (value > 0);

	    	print_message(&digits[pos]);
	}
	
	// Show the prompt, with the end status of the previous command if any

	static void print_prompt(int status) {

		print_message(prompt_start);

	    	if (status != no_status) {
	        	if (WIFEXITED(status)) { //checking 

	            		print_message(exit_label);
	            		print_number(WEXITSTATUS(status)); //get the exit code and print it
				print_message(status_end);

	        	} else if (WIFSIGNALED(status)) { // if command get a signal

	            		print_message(signal_label);
	            		print_number(WTERMSIG(status)); //get the signal number that stopped the prog and print it
				print_message(status_end);
	        	}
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
	
	// Run a command in a child process and wait for its end
	static int execute_command(const char *command) {

	    	int status;
		pid_t pid = fork();

	    	if (pid == -1) {
	        	die("fork");
	    	}
	    	if (pid == 0) {
	        	execlp(command, command, (char *)NULL);
	        	perror("execlp");       // Only reached if execlp failed
	        	_exit(EXIT_FAILURE);
	    	}
	    	if (wait(&status) == -1) { // write in status how fils finished the process
	        	die("wait");
		} 
		return status;
	
	}
	// Return 1 if typed command is exit
	static int is_exit_command(const char *command) {
	    return strcmp(command, exit_cmd) == 0;
	}
	
	static void quit_shell(void) {
	    print_message(bye_msg);
	    exit(EXIT_SUCCESS);
	}
	
	
	int main(void) {
	    	char command[buffer_size];
		int status = no_status;
	    	print_message(welcome_msg);
	
	    	while (1) {
	        	print_prompt(status);
	        	if (read_command(command)==0 || is_exit_command(command)==1) {
	         		quit_shell();
	        	}
	        	if (command[0] == '\0') {  //show the prompt again
	            		continue;
	        	}
	        	status=execute_command(command);
		}
	
	
	}
