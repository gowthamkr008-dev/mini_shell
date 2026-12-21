#include "shell.h"
#include <signal.h>

char *external_cmd[153];
extern char prompt[50];

list *head = NULL;
char *cmd;

int pid, status;

void signal_handler(int sig_num)
{

  if (sig_num == SIGINT || sig_num == SIGTSTP)      //signal receive is ctrl + c or ctrl + z run lines
  {
    printf("\n");
    if (pid > 0)                       
      kill(pid, sig_num);
    else                                                 //the pid is zero prompt the prompt as like normal prompt 
      printf(ANSI_COLOR_GREEN "%s " ANSI_COLOR_RESET, prompt);

    fflush(stdout);
  }

  if (sig_num == SIGCHLD)                      //signal receive the if child is done the process clear the resource
  {
    int st, child;
    while ((child = waitpid(-1, &st, WNOHANG)) > 0)
      delete_job(child, &head);
  }

  if (sig_num == SIGSEGV)                    //any child process has appear the segmenataion fault it reun this conditions
  {
    printf("Segmentation Fault\n");
    signal(SIGSEGV, SIG_DFL);
    exit(sig_num);
  }
}

void scan_input(char *prompt, char *input)
{

  signal(SIGINT, signal_handler);
  signal(SIGTSTP, signal_handler);

  signal(SIGCHLD, signal_handler); 

  extract_external_commands(external_cmd);     //the files has some external command that command will store to the array of charcter pointer 

  while (1)                                    //it will run until the user enter the exit 
  {

    strcpy(input, " "); 
    printf(ANSI_COLOR_GREEN "%s " ANSI_COLOR_RESET, prompt);  //print the prompt with the colour 
    if (scanf("%[^\n]", input) == EOF)    //read the command from the user 
    {
      printf("\nexit\n");
      exit(0);
    }
    getchar();

    if (strncmp(input, "PS1=", 4) == 0)    //the user enter PS1=user change the user name 
    {
      if (input[4] != ' ')
      {
        strcpy(prompt, input + 4);
      }
      else
      {
        printf("Command %s not found", input + 4);
      }
    }
    else
    {

      cmd = get_command(input);                    //using the get command function extract only first the commands  
      int ret = check_command_type(cmd);           //check cmd type to identify what type of command is this 

      if (ret == BUILTIN)                          //the command is buitin execute the  internal command function
      {
        execute_internal_commands(input);
      }
      else if (ret == EXTERNAL)                    //the command is external execute the external command function using the child process 
      {
        pid = fork();                             //using fork to create the child process 
        if (pid == 0)                             //run the external command using this child process 
        {
          setpgid(0, 0);
          signal(SIGINT, SIG_DFL);                   //inthe child process ctrl +c and ctrl +z is don the default task
          signal(SIGTSTP, SIG_DFL);
          execute_external_commands(input);
          exit(0);
        }
        else if (pid > 0)
        {
          setpgid(pid, pid);
          waitpid(pid, &status, WUNTRACED);
          if (WIFSTOPPED(status))                     //child process is stoped 
          {                                    
            insert_first_cmd(&head, pid, input); 
            printf(" Stopped  %s\n", input);
          }
          pid = 0;
        }
        else
        {
          printf("Fork fail\n");
        }
      }
      else if (strcmp(input, " ") != 0)
      {
        printf("%s command not found\n", cmd);
      }

      free(cmd);
    }
  }
}

/*

  // if(sig_num == SIGINT)
  // {
  //   printf("\n");
  //   if(pid == 0)
  //   {
  //     printf("%s",prompt);
  //     fflush(stdout);
  //   }
  // }
  // if( sig_num == SIGTSTP  )
  // {
  //  printf("\n");
  //   if(pid == 0)
  //   {
  //     printf("%s ",prompt);
  //     fflush(stdout);
  //   }else{
  //     // int pid = getpid();
  //     // printf("\n");
  //     if(insert_first_cmd (&head,pid,cmd) == -1){
  //       printf("insert failure\n");
  //     }
      // list *temp = head;
      // while(temp != NULL){
      //   printf("%d  %s\n",temp->pid,temp->cmd);
      //   fflush(stdout);
      //   temp = temp->link;
      // }
      // }
    // }







*/