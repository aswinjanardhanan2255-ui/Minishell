#include "main.h"

void execute_internal_commands(char *input_string) {

    //printf("Hi iam from the internal_command files\n");
    //printf("The input_string is %s\n",input_string);

    //step 1 : compare and check input_string is exit or not
    if( strcmp ( input_string, "exit") == 0 )
    {
        exit(1);
    }
    //step 2 : compare and check input_string is pwd or not
    else if ( strcmp ( input_string, "pwd") == 0 )
    {
        char str[100];
        getcwd(str, sizeof(str));
        printf("%s\n",str);
    
    }
    //step 3 : compare and check input_string is cd or not 
    else if ( strncmp ( input_string, "cd", 2) == 0 ) 
    {
        char buff[20];
        strcpy(buff, input_string+3);  //cd new_path
        chdir(buff);
    
    }
    //step 4 : compare and check input_string is echo or not 
    else if ( strncmp ( input_string, "echo", 4) == 0 )
    {
        //step 4.1 : compare and check input_string is echo $SHELL or not
        if (strncmp (&input_string[5], "$SHELL", 6) == 0) {
            
            printf("%s \n",getenv("SHELL"));
        }
        //step 4.2 : compare and check input_string is echo $? or not
        else if (strncmp (&input_string[5], "$?", 2) == 0) {
            
            //Later we will do
        }
        //step 4.3 : compare and check input_string is echo $$ or not
        else if (strncmp (&input_string[5], "$$", 2) == 0) {
            
            printf("%d \n",getpid());
        }
        else {
            printf("\n");
        }
    }
}