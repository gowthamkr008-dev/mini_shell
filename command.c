//list command
#include "shell.h"
extern   char *external_cmd[153];
static const char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
                          "set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
                          "exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help","fg","bg","jobs", NULL };

extern int status;
extern list * head;
extern int pid;

char *get_command(char *input_string)
{
	
	int len =0;
	
	while(input_string[len] != '\0' && input_string[len] != ' '){
		len++;
	}
	
	char command[strlen(input_string)];
	strcpy(command,input_string);
	
	char *cmd = malloc(len * sizeof(char));
	
	strtok(command," ");
	strcpy(cmd,command);
	return cmd;
}


int check_command_type(char *command)
{
	
	int i =0,j;
	for ( i = 0; builtins[i] != NULL; i++) 
	{
		if(strcmp(command,builtins[i]) == 0){
			return BUILTIN;
		}
	}
	
	for ( j = 0; external_cmd[j] != NULL; j++) 
	{
		if(strcmp(command,external_cmd[j]) == 0)
		{
		return EXTERNAL;
	}
}

return NO_COMMAND;
}


void execute_internal_commands(char *input_str)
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

	// check the input_str contain cd or not
	if( strncmp(input_str,"cd",2) == 0) {
		printf("cd\n");
		// ->syscal "chdir" use to change the directory
	chdir(input_str + 3);	
	getcwd(buff,99);
	printf("%s\n",buff);	
	}

	if(strncmp(input_str,"pwd",3) == 0){
		printf("pwd\n");
		getcwd(buff,99);
		printf("%s\n",buff);
		return ;
	}

	if(strcmp(input_str,"clear")==0){
    system("clear");
	}


	if(strncmp(input_str,"exit",4) == 0){
		exit(0);
	}

	int i =4;
	if(strncmp(input_str,"echo",4) == 0){
		while(input_str[i] == ' ')i++;
		if(strcmp(input_str+i,"$$")==0){
			printf("%d\n",getpid());
		}else if(strcmp(input_str+i,"$?")==0){
			printf("%d\n",WEXITSTATUS(status));
		}else if(strcmp(input_str+i,"$SHELL") == 0){
			printf("%s\n",getenv("SHELL"));
		}
	}
	
	if(strcmp(input_str,"jobs") == 0){


		if(head != NULL){
			list * temp = head;
			while(temp){
				printf("%s\n",temp->cmd);
				temp = temp->link;
			}
		}
		//print the linked list 
		//list contain NULL nothing return
		// if not print only prin thr command 
	}

	if(strcmp(input_str,"fg") ==0){

	if(head == NULL){
		printf("fg: current: no such job\n");
	}else{
		pid = head->pid;
		kill(head->pid,SIGCONT);
		printf("%s\n",head->cmd);
		waitpid(head->pid,&status,WUNTRACED);
		delete_first(&head);
		pid = 0;
	}

		//continue the process using the 
		// kill(head-> pid,SIGCONT)//wait the process has to complete until the process get over
		// use waitpid(head->pid,&status,WUNTRACED);
		// delete first
	}

	if(strcmp(input_str,"bg") == 0){
		kill (head->pid,SIGCONT);
		// register the signals or signal handelr
		signal(SIGCHLD,signal_handler);

	}
	



}






