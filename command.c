#include "shell.h"
#include <signal.h>

static const char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
																 "set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
																 "exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", "fg", "bg", "jobs", NULL};


extern char *external_cmd[153];// external command names

extern int status;
extern list *head;
extern int pid;

char *get_command(char *input_string)
{

	int len = 0;

	while (input_string[len] != '\0' && input_string[len] != ' ')  				// count the length of the first word
	{
		len++;
	}

	char command[strlen(input_string)];
	strcpy(command, input_string);																				// copy, because strtok modifies it

	char *cmd = malloc(len * sizeof(char));

	strtok(command, " "); 																							// cut at the first space
	strcpy(cmd, command);
	return cmd;
}

int check_command_type(char *command)																// this function will Decide whether a command is built-in, external or unknown
{

	int i = 0, j;
	for (i = 0; builtins[i] != NULL; i++)																//search in built in 
	{
		if (strcmp(command, builtins[i]) == 0)
		{
			return BUILTIN;
		}
	}

	for (j = 0; external_cmd[j] != NULL; j++)												//search in external 
	{
		if (strcmp(command, external_cmd[j]) == 0)
		{
			return EXTERNAL;
		}
	}
	return NO_COMMAND;                           									//both nor found the command is unknown
}

void execute_internal_commands(char *input_str)									// Run a built-in command
{
	/*
	1.cd
	2.pwd
	3.exit
	4.echo $$
	5.echo $?
	6.echo $SHELL
	7.jobs
	8.fg
	9.bg
	*/

	char buff[100];

	if (strncmp(input_str, "cd", 2) == 0)    								// cd: change directory and print the new path
	{
		chdir(input_str + 3);
		getcwd(buff, 99);
		printf("%s\n", buff);
	}

	if (strncmp(input_str, "pwd", 3) == 0)   								 // pwd: print the current directory
	{
		getcwd(buff, 99);
		printf("%s\n", buff);
		return;
	}

	if (strncmp(input_str, "exit", 4) == 0) 								// exit: close the shell
	{
		exit(0);
	}

	int i = 4;   																						// position after "echo"

	if (strncmp(input_str, "echo", 4) == 0)
	{

		while (input_str[i] == ' ')														// skip spaces
			i++;

		if (strcmp(input_str + i, "$$") == 0)									// shell's PID
		{
			printf("%d\n", getpid());
		}
		else if (strcmp(input_str + i, "$?") == 0) 					 // last exit status
		{
			printf("%d\n", WEXITSTATUS(status));
		}
		else if (strcmp(input_str + i, "$SHELL") == 0)   		 // SHELL variable
		{
			printf("%s\n", getenv("SHELL"));
		}else{
			printf("%s\n",input_str + i);
		}
	}

	if (strcmp(input_str, "jobs") == 0)     						  // jobs: print all jobs in the list
	{
		if (head != NULL)
		{
			list *temp = head;
			while (temp != NULL)
			{
				printf("%s\n", temp->cmd);
				temp = temp->link;
			}
		}
	}

	if (strcmp(input_str, "fg") == 0)										// fg: resume the latest job in the foreground
	{
		if (head == NULL)
		{
			printf("fg: current: no such job\n");
		}
		else
		{
			pid = head->pid;
			kill(head->pid, SIGCONT);											 // resume it
			printf("%s\n", head->cmd);
			waitpid(head->pid, &status, WUNTRACED);				// wait until it exits or stops
			delete_first(&head);
			  if (WIFSTOPPED(status))                    // stopped again (Ctrl+Z)
          {                                    
            insert_first_cmd(&head, pid, input_str); 
            printf(" Stopped  %s\n", input_str);
          }
			pid = 0; // no foreground job
		}
	}

	if (strcmp(input_str, "bg") == 0 && head != NULL)  // bg: resume the latest job in the background
	{
		kill(head->pid, SIGCONT);
		signal(SIGCHLD, signal_handler);								// handle it when the child changes state
	}
}