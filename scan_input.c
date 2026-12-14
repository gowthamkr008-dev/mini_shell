#include "shell.h"

char *external_cmd[153];
extern char prompt[50];
list * head = NULL;
char *cmd;

int pid,status;

void signal_handler(int sig_num)
{
  
  if(sig_num == SIGINT)
  {
    printf("\n");
    if(pid == 0)
    {
      printf("%s",prompt);
      fflush(stdout);
    }
  }


  
  if( sig_num == SIGTSTP  )
  {
   printf("\n");
    if(pid == 0)
    {
      printf("%s ",prompt);
      fflush(stdout);
    }else{
      // int pid = getpid();
      // printf("\n");
      if(insert_first_cmd (&head,pid,cmd) == -1){
        printf("insert failure\n");
      }
      list *temp = head;
      while(temp != NULL){
        printf("%d  %s\n",temp->pid,temp->cmd);
        fflush(stdout);
        temp = temp->link;
      }

      

     

      // with command press ctrl + z it process has stoped  
      // store the command 
      /*
      logic for the insert first or insert last 
      // inserting ths stopped process in sll ->insert first()
      */

      
    }
    
  }

  if(sig_num == SIGCHLD){
    //logit to clear the resources
    waitpid(head->pid,&status,WNOHANG);
    delete_first(&head);
  }
  




  if(sig_num == SIGSEGV)
  {
    printf("Segmentation Fault\n");
    signal(SIGSEGV,SIG_DFL);
    exit(sig_num);
  }

}




/*

write in the logic in the signal function 
job commands store in the single linked list
typedef struct jobs{
	int pid;
	char cmd[25];	        //store the commmand 
	struct list *link;
}jobs;



*/


void scan_input(char *prompt,char * input)
{
  
  signal(SIGINT,signal_handler);
  signal(SIGTSTP,signal_handler);
  
  extract_external_commands(external_cmd);
  
  while(1)
  {
    
    strcpy(input," ");
    printf("%s ",prompt);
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