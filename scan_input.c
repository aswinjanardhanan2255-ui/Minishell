#include "main.h"

char *argv[30];
int pid = 0;
int status;
char copy_input_string[50];
char *external_commands[200];
extern Stopped_Process_List *head;

void scan_input(char *prompt, char *input_string) {

    //Requirements

    //1. prompt
    signal(SIGINT, signal_handler);
    signal(SIGTSTP, signal_handler);

    extract_external_commands(external_commands);

    while(1) {

        printf("%s ",prompt);
        scanf(" %[^\n]",input_string);
        //getchar();

        /*Validate the input_string is PS1 or not (we can use either strstr or strncmp) */
        if ( (strncmp(input_string, "PS1=", 4)) == 0) {

            //My input string is PS1

            //step1 : validate the space is present or not -> use strchr
            if(strchr(&input_string[4], ' ') != NULL) {
                
                //space is present don't change the prompt
                continue;
            } 

            //else space is not present we want to change the prompt -> use strcpy to copy after PS1=
            strcpy(prompt, input_string+4);
            
        }
        else {
            //Step2 => To get only the first word of input_string
                        //To compare and check what type of command is it
            char *cmd = get_command(input_string);
            //printf("The first word is %s\n",cmd);

            //step3 => with this command we can compare and check what type of command it is               
            int res = check_command_type(cmd);
            //printf("The command is %d\n",res);

            if(res == BUILTIN)  //cmd is builtin
            {
                //function call to execute the builtin command
                execute_internal_commands(input_string);

            
            } else if (res == EXTERNAL)  // cmd is external command
            {
                int pipe_flag = 0;
                 
                //step1 : convert 1D array(input_string) to 2D array (argv) for execvp
                int len = strlen(input_string);

                //take a copy of input string before tokenizing it
                strcpy(copy_input_string, input_string);

                char *temp = input_string;
                
                char *token;
                int i = 0;

                token = strtok(temp, " ");

                while( token) {
                    argv[i++] = token;
                    token = strtok ( NULL, " ");
                }
                argv[i] = NULL;
  
                //step 2 : Validate pipe is present or not
                for(i = 0; argv[i] != NULL; i++) {

                    if( strcmp (argv[i], "|") == 0) {
                        pipe_flag = 1;
                        break;
                    }
                }
                //create a child process
                pid = fork();
                if(pid == 0) {
                    //child
                    signal(SIGINT, SIG_DFL);
                    signal(SIGTSTP, SIG_DFL);
                    if (pipe_flag == 1) {
                        //use implement n pipe logic here
                        implement_n_pipe(argv);
                        exit(0);
                    
                    } else {
                    //to execute the external commands
                        execute_external_commands(input_string);
                    }
                
                } else if(pid > 0) {
                    //parent
                    waitpid(pid, &status, WUNTRACED);
                    pid = 0;

                } else {
                    perror("fork");
                }
            
            } else if (strcmp (input_string , "jobs") == 0) {

                //Implement jobs  -> use the display list function
                if (head == NULL) {
                    printf("No Stopped jobs\n");

                } else {
                    Stopped_Process_List *temp = head;

                    while (temp != NULL) {
                        printf("[%d]\t stopped\t %s\n",temp->pid,temp->input_string);
                        temp = temp->next_link;
                    }
                }

            } else if (strcmp (input_string , "fg") == 0) {
                //Implement fg
                if (head == NULL) {
                    printf("fg : no jobs\n");
                }
                else {
                    Stopped_Process_List *job = head;
                    head = head->next_link;  //remove from list

                    printf("Foregrounding : %s\n", job->input_string);

                    //continue the process
                    kill(job->pid, SIGCONT);

                    waitpid(job->pid, &status, WUNTRACED);

                    //if stopped again, reinsert
                    if (WIFSTOPPED(status)) {
                        job->next_link = head;
                        head = job;
                    } 
                    else {
                        free(job);  //finished
                    }
                }

            } else if (strcmp (input_string , "bg") == 0) {
                //Implement bg
                if (head == NULL) {
                    printf("bg : no jobs\n");
                }
                else {
                    Stopped_Process_List *job = head;
                    head = head->next_link;  //remove from list

                    printf("Running in backfround : %s\n", job->input_string);

                    kill(job->pid, SIGCONT);

                    free(job);   //in background ->shell doesn't track it
                }
                
            }
            
            else {
                //NO_COMMAND
                printf("Command '%s' not found\n",input_string);
            }
        }        
    }
}
