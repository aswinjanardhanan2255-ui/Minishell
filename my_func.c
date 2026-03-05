#include "main.h"

extern char* external_commands[200];

void extract_external_commands(char **external_commands) 
{
    char ch;
    char buf[50] = {'\0'};
    int i = 0, j = 0;

    //step1 : open the external_cmd.txt in read mode -> using only system calls
    int fd = open("external_cmd.txt", O_RDONLY);

    if(fd == -1) {
        perror("open");
        exit(1);
    }

    //step2 : read the commands one by one
    while ( read(fd, &ch, 1) > 0)
    {
        if(ch != '\n') {
            buf[i++] = ch;

        } else {

            //step3 : allocate memory dynamically for columns
            external_commands[j] = calloc( strlen(buf) + 1, sizeof(char) );

            //step4 : store the command into the 2D array
            strcpy(external_commands[j], buf );
            j++;
            external_commands[j] = '\0';

            memset(buf, '\0', 50);
            i = 0;  
        }
    }
    //to print the last external commmand i.e znew
    if(i > 0) {
        
        external_commands[j] = calloc( strlen(buf) + 1, sizeof(char) );
        strcpy(external_commands[j++], buf );
        external_commands[j] = '\0';
    }

    external_commands[j] = NULL;  //to terminate the 2D array
    close(fd);
    
    
    // int T = 0;
    // while( external_commands[T] != NULL) {

    //     printf("%s\n",external_commands[T]);
    //     T++;
    // }

}



int check_command_type(char *command) {

    //check the command is valid or not
    //printf("The command is %s\n", command);

    char flag_builtin = 0, flag_external = 0;

    //List of builtin commands
	char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
						"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
						"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", NULL};

    //step 1 : check the command is builtin or not
    for (int i = 0; builtins[i] != NULL; i++) 
    {
        if ( strcmp (command, builtins[i]) == 0 ) 
        {
            flag_builtin = 1;
            //cmd is built_in command macro = 1
            break;
        }
    }

    //step2 : check the command is external or not
    for(int i = 0; external_commands[i] != NULL; i++) 
    {
        if ( strcmp (command, external_commands[i] ) == 0 ) 
        {
            flag_external = 1;
            //cmd is external command macro 2
            break;
        }
    }

    //step 3 : no need check for if the command is not builtin or not External then return No_cmd
    if (flag_builtin)
        return BUILTIN;

    else if(flag_external)
        return EXTERNAL;
        
    else 
        return NO_COMMAND;
}


void implement_n_pipe(char *argv[])
{
    int argc = 0;
    while(argv[argc] != NULL) 
        argc++;

    //printf("argc = %d\n",argc);

    int i;
    int cmd_pos[argc];
    int cmd_count = 0;

    // STEP 1: Validate CLA 
    if (argc < 3) {
        printf("Usage: cmd | cmd [ | cmd ]\n");
        return;
    }

    // STEP 2 & 3: Find pipes and store cmd positions 
    cmd_pos[cmd_count++] = 0;

    for (i = 0; i < argc; i++) {
        if (strcmp(argv[i], "|") == 0) {
            argv[i] = NULL;
            cmd_pos[cmd_count++] = i + 1;
        }
    }

    int fd[2];
    
    // STEP 4: Loop through commands 
    for (i = 0; i < cmd_count; i++) {

        /* don't create pipe in last iteration */
        if (i != cmd_count - 1) {
            pipe(fd);
        }

        pid_t pid = fork();

        if (pid == 0) {   // CHILD

            // output redirection except last cmd 
            if (i != cmd_count - 1) {
                // close unused fds
                close(fd[0]);
                dup2(fd[1], 1);
            }
            close(fd[1]);

            execvp(argv[cmd_pos[i]], &argv[cmd_pos[i]]);
            perror("execvp");
            exit(1);
        }
        else {   // PARENT

           // wait(NULL);    

            if (i != cmd_count - 1) {
                close(fd[1]); // parent closes write end
                dup2(fd[0], 0);
                close(fd[0]);
            }
        }
    }
     //wait for all the children
    for(int i = 0; i < cmd_count; i++)
        wait(NULL);

    return;

    /* minishell$ ls -l | grep txt | wc
    argc = 7
        1       9      65
    minishell$ ls | wc
    argc = 3
        11      11     147
    minishell$ */
}   

