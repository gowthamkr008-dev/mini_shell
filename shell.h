#ifndef MAIN_H
#define MAIN_H

// #include <stdio.h>
// #include <string.h>
// #include <stdlib.h>
// #include <fcntl.h>
// #include <unistd.h>
// #include "system.h"
// #include <sys/wait.h>
// #include <system.h>
// #include <signal.h>
// #include <sys/types.h>
// #include <sys/stat.h>
// #include <stddef.h>

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <stddef.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>



#define BUILTIN		1
#define EXTERNAL	2
#define NO_COMMAND  3

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"


typedef struct slist{
  int pid;
  char cmd[150];
  struct slist *link;
}list;


void scan_input(char *prompt, char *input);
char *get_command(char *input_string);

void copy_change(char *prompt, char *input_string);

int check_command_type(char *command);
void echo(char *input_string, int status);
void execute_internal_commands(char *input_string);
void execute_external_commands(char *input_string);
void signal_handler(int sig_num);
void extract_external_commands(char **external_commands);
void extract_external_commands_clear(char **external_commands);
void execute_multi_pipe(int count,char *cmd[]);

int insert_first_cmd(list **head,int pid,char *cmd);


int validation(int argc,char *argv[],int *cmd_pos,int *count);
void delete_first(list **head);

void delete_job(int child,list **head);
#endif