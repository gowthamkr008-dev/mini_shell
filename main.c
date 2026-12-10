// #include<stdio.h>
#include "shell.h"
// void scan_input(char *prompt, char *input);
    char prompt[50] = "minishell$";

int main()
{
  
    system("clear");
    char input[25];

    scan_input(prompt,input);
    
    return 0;
}