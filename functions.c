#include "shell.h"
extern   char *external_cmd[153];

void extract_external_commands(char **external_commands)
{
  
  int fd = open("external_cmd.txt",O_RDONLY);
  
  if(fd == -1){
    perror("Error ");
    return ;
  }
  
  char data[160],ch;
  
  int i =0,j = 0;
  
  while (read(fd,&ch,1) > 0)
  {
    if(ch != '\n' )
    {
      data[i++] = ch;
    }else if(i != 0 ){
      data[i++] = '\0';
      external_commands[j] =(char *) malloc(i * sizeof(char));
      if(external_commands[j] == NULL){
        perror("Error ");
        return;
      }
      strcpy(external_commands[j],data);
      external_cmd[j][strlen(data)-1] = '\0';
      j++;
      i = 0;
    }
  }
  
  if(i > 0)
  {
    data[i++] = ch;
    data[i++] = '\0';
    external_commands[j] = malloc(i * sizeof(char));
    if(external_commands[j] != NULL)
    {
       strcpy(external_commands[j],data);
      external_cmd[j][strlen(data)-1] = '\0';
      j++;


    }
    i = 0;
  }
  external_commands[j] = NULL;
  close(fd);
}


int insert_first_cmd(list **head,int pid,char *cmd){
 	list *new = malloc(sizeof(list));
	if(new == NULL){
	    return -1;
	}
	new->pid = pid;
	new->link = *head;
  strcpy(new->cmd,cmd);
  *head = new;
	return 0;
}


void commands_clear(char **commands)
{
  for(int i =0;commands[i];i++){
    free(commands[i]);
  }
}


void execute_external_commands(char *input_string)
{
  
  char *cmd[50];
  int i =0,pipe =0;
  char *c;
  c = strtok(input_string," ");
  while (c)
  {
    
    if(strcmp(c,"|") == 0){
      pipe =1;
    }
    
    cmd[i] = malloc(strlen(c) + 1 * sizeof(char));
    if(cmd[i] != NULL)
    {
      strcpy(cmd[i],c);
      i++;
    }else{
      perror("error ");
      return ;
    }
    c = strtok(NULL," ");
  }
  cmd[i] = NULL;

  if(pipe == 0){
    execvp(cmd[0],cmd);
    commands_clear(cmd);


  }else{
    execute_multi_pipe(i,cmd);
    commands_clear(cmd);

  }

  
}

void execute_multi_pipe(int count,char *cmd[]){
  int cmd_pos[count];
  cmd_pos[0] =0;
  int cmd_count = 1;

  if(validation(count ,cmd,cmd_pos,&cmd_count) == -1 ){
    printf("Usage: <command1> '|' <command2> '|' <command3> etc\n");
    return ;
  }
 for(int i = 0 ;i < cmd_count;i++){
  int status,ret;
  int fd[2];

  if(i != (cmd_count) ){
 
  int status = pipe(fd);
  }

  int pid = fork();
  switch(pid){
    case -1:
    printf("Error ");
    return ;

    case 0:
    {
      if(i != (cmd_count -1) ){
      close(fd[0]);//close the read end
      dup2(fd[1],STDOUT_FILENO);
      close(fd[1]);
      }
      if(execvp(cmd[cmd_pos[i]],cmd + cmd_pos[i]) ==-1){
        perror("Error ");
        exit(1);
      }

      exit(0);
    }
    break;

    default:
    {
      if(i != (cmd_count -1)){
      close(fd[1]);
      dup2(fd[0],STDIN_FILENO);
      close(fd[0]);
      }
      do{
       ret =  waitpid(pid,&status,WNOHANG);
      }while(ret == 0);

    }
    break;
  }
}



}
void delete_first(list **head){
  if(*head == NULL){
    return;
  }
  list *temp = *head;
  *head = (*head)->link;
  free(temp);
  return ;
}

void delete_job(int child,list **head)
{
    list **p = head;
    while (*p != NULL) {
        if ((*p)->pid == child) {
            list *temp = *p;
            *p = temp->link;
            free(temp);
            return;
        }
        p = &(*p)->link;
    }
}

int validation(int argc,char *argv[],int *cmd_pos,int *count){
  signal(SIGSEGV,signal_handler );

  // printf("start\n\n");
  int i = 0;
  while(i != argc){
    // printf("%s ",argv[i]);
    if(strcmp(argv[i],"|") == 0){
      free(argv[i]);
      argv[i] = NULL;
      cmd_pos[*count] = i + 1;
       (*count)++;
    }
    i++;
  }

  // int j=0;
  // printf("%d\n",*count);
  
  // while(argv[j]){
  //   // if(argv[j] != NULL)
  //   printf("%s ",argv[j++]);
  // }



  // printf("done\n\n");
  if(argv[cmd_pos[*count-1]] != NULL ){
    return 0;
  }else{
    return -1;
  }
}




  //convert the input string[] - > 2d array cmd[][]
//   int i =0,j=0;
//   char command[100];
//   char *cmd[50];
//   char *c = strtok(input_string," ");
//   int pipe = 0;
//   while(c){
//     //  printf("%s\n",c);
//      cmd[i] = malloc(strlen(c) +1 * sizeof(char));
//      if(cmd[i] == NULL){
//       printf("Allocation failure\n");
//       return ;
//      }
//      strcpy(cmd[i],c);
//      cmd[i][strlen(c)-1] = '\0';
     
//     c = strtok(NULL ," ");
//     if(strcmp(c,"|") ==0){
//       printf("pipe present\n");
//       pipe = 1;
//      }
//     // cmd[i] = c;
//     i++;
//   }
  

//   while(cmd[j] != NULL){
//     printf("%s\n",cmd[j++]);
//   }
//   // execvp(cmd[0],cmd);

//   printf("\n");
// }


// /*
//   // if(pipe == 0){
//   // }else{
//     // printf("pipe present\n");
//   // }


  
//   while(cmd[j]){
//     printf("%s",cmd[j++]);
//   }

//   /*

//   check the pipe present or not 
//   if pipe is not present{
  
//   execvp(cmd[0],cmd);
  
//   }else {
//   pipe is process

//   write the n pipe logic code 
  
//   }

//   */
