#include "shell.h"

char *external_cmd[153];
extern char prompt[50];
list * head = NULL;
char *cmd;

int pid,status;

void signal_handler(int sig_num)
{

   if (sig_num == SIGINT || sig_num == SIGTSTP) {
        printf("\n");
        if (pid > 0)
            kill(-pid, sig_num);      /* this actually stops sleep */
        else
          printf(ANSI_COLOR_GREEN "%s " ANSI_COLOR_RESET,prompt);

        fflush(stdout);
    }
 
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
    
  

 if (sig_num == SIGCHLD) {
    int st, child;
    while ((child = waitpid(-1, &st, WNOHANG)) > 0)
        delete_job(child,&head);
}

  if(sig_num == SIGSEGV)
  {
    printf("Segmentation Fault\n");
    signal(SIGSEGV,SIG_DFL);
    exit(sig_num);
  }

}



void scan_input(char *prompt,char * input)
{
  
  signal(SIGINT,signal_handler);
  signal(SIGTSTP,signal_handler);

  signal(SIGCHLD, signal_handler);//ai
  
  extract_external_commands(external_cmd);
  
  while(1)
  {
    
    strcpy(input," ");
    // printf("%s ",prompt);
    printf(ANSI_COLOR_GREEN "%s " ANSI_COLOR_RESET,prompt);
// fflush(stdout);
    if(scanf("%[^\n]",input) == EOF){
      printf("\nexit\n");
      exit(0);
    }
      getchar();
 
    
    if(strncmp(input,"PS1=",4) == 0)
    {
      if(input[4] != ' '){
        strcpy(prompt,input + 4);
      }else{
        printf("Command %s not found",input + 4);
      }
    }else{
      
      cmd = get_command(input);
      int ret = check_command_type(cmd);
      
      if(ret == BUILTIN){
        execute_internal_commands(input);
      }else if(ret == EXTERNAL){
        pid = fork();
        if(pid == 0){
          setpgid(0, 0);
          signal(SIGINT,SIG_DFL);
          signal(SIGTSTP,SIG_DFL);
          execute_external_commands(input);
          exit(0);
        
        }else if(pid > 0){
           setpgid(pid, pid);

          waitpid(pid,&status, WUNTRACED);
          if(WIFSTOPPED(status)){                  /* it was stopped by Ctrl+Z */
            insert_first_cmd(&head, pid, input); /* add it here */
            // printf(" %s\n", input);
          }
          pid = 0;
        }else{
          printf("Fork fail\n");
        }
      }else if(strcmp(input," ")!=0){
        printf("%s command not found\n",cmd);
      }
      
      free(cmd);
    }

  }

}