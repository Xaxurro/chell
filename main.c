#define _POSIX_C_SOURCE 200809L

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "cstring.h"

#define PROMPT_DEFAULT "> "
#define PROMPT_ENV "PROMPT"
static const vstring ARGUMENT_SEPARATOR = { .data = " ", .size = 1};

// @func: set_prompt
// @desc: set's the shell's prompt, falls back to "> " if $PROMPT is not defined, and the prints it
void set_prompt() {
	char *PROMPT = getenv(PROMPT_ENV);
	if (!PROMPT) {
		setenv(PROMPT_ENV, PROMPT_DEFAULT, 1);
		PROMPT = PROMPT_DEFAULT;
	}
	printf("%s", PROMPT);
}

// @func: read_line
// @desc: Gets input from the user
void read_line(vstring* command) {
	char* line;
	size_t line_size;

	if (getline(&line, &line_size, stdin) == -1)
		if (!feof(stdin)) perror("ch: read_line");

	*command = vstring_from(line);
	// Remove '\n'
	vstring_remove_right(command, 1);
}

void parse_arguments(vstring* command, vstring arguments[], size_t argument_count) {
	vstring_split(command, &ARGUMENT_SEPARATOR, arguments, argument_count);
}

void execute_command(vstring arguments_vstring[], size_t argument_count) {
	pid_t pid = fork();

	// Error forking
	if (pid < 0) {
		perror("ch: execute_command");
		exit(1);
	}

	size_t max_size = 0;
	for (size_t i = 0; i < argument_count; i++) {
		if (arguments_vstring[i].size > max_size) max_size = arguments_vstring[i].size;
	}
	max_size++;

	char storage[argument_count][max_size];
	char* arguments[argument_count + 1];
	for (size_t i = 0; i < argument_count; i++) {
		vstring_to_cstr(&arguments_vstring[i], storage[i], max_size);
		arguments[i] = storage[i];
	}

	arguments[argument_count] = NULL;

	// Child process
	if (pid == 0) {
		if (execvp(arguments[0], arguments) == -1) {
			perror("ch: child process");
		}
		exit(1);
	}

	pid_t wpid;
	int status;
	do {
		wpid = waitpid(pid, &status, WUNTRACED);
	} while (!WIFEXITED(status) && !WIFSIGNALED(status));
}

// @func: loop
// @desc: prompt's shell -> waits for user command -> executes command -> retrieves exit code
int loop() {
	set_prompt();
	vstring command;
	read_line(&command);

	// Have to +1 because if there is 3 separators, there are 4 sections
	size_t argument_count = vstring_count(&command, &ARGUMENT_SEPARATOR) + 1; 
	vstring arguments[argument_count];
	parse_arguments(&command, arguments, argument_count);

	execute_command(arguments, argument_count);

	printf("\nfull command:" VSF "\n", (int)command.size, command.data);
	printf("\narguments(%d): ", (int)argument_count);
	for (size_t i = 0; i < argument_count; i++) 
		printf("\"" VSF "\" ", (int)arguments[i].size, arguments[i].data);
	return 0;
}

int main() {
	int finish_shell;
	do {
		finish_shell = loop();
	}
	while (finish_shell == 1);
	unsetenv("PROMPT");
	return 0;
}
