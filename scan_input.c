#include "shell.h"

char *external_cmd[153];
extern char prompt[50];

int pid,status;

void signal_handler(int sig_num)
{
  
  if(sig_num == SIGINT || sig_num == SIGTSTP  )
  {
    printf("\n");
    if(pid == 0)
    {
      printf("%s",prompt);
      fflush(stdout);
    }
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
  
  extract_external_commands(external_cmd);
  
  while(1)
  {
    
    strcpy(input," ");
    printf("%s ",prompt);
    if(scanf("%[^\n]",input) == EOF)
    {
      printf("\n");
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
      
      char *cmd = get_command(input);
      int ret = check_command_type(cmd);
      
      if(ret == BUILTIN){
        execute_internal_commands(input);
      }else if(ret == EXTERNAL){
        pid = fork();
        if(pid == 0){
          signal(SIGINT,SIG_DFL);
          signal(SIGTSTP,SIG_DFL);
          execute_external_commands(input);
          exit(0);
        
        }else if(pid > 0){
          
          waitpid(pid,&status, WUNTRACED);
          pid =0;
        }else{
          printf("Fork fail\n");
        }
      }else{
        printf("%s command not found\n",cmd);
      }
      
      free(cmd);
    }

  }

}