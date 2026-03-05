#include "main.h"

extern char prompt[20];
extern char input_string[50];
extern char copy_input_string[50];
extern int pid;

Stopped_Process_List *head = NULL;

void signal_handler(int sig_num) 
{
    if (sig_num == SIGINT) {

        //child is present or not
        //if child is not present : we will printing it
        if(pid == 0) {
            printf("\n");
            printf("%s ",prompt);
            fflush(stdout);
        }
        
    
    } else if(sig_num == SIGTSTP) {
        //if child is not present
        if (pid == 0) {
            printf("\n");
            printf("%s ",prompt);
            fflush(stdout);
        
        } else {

            //Store the stopped process into the Linked list - use insert first
            Stopped_Process_List *temp;

            //create node
            Stopped_Process_List *newnode = malloc(sizeof(Stopped_Process_List));

            //validate newnode
            if(!newnode) {
                printf("Memory allocation failed\n");
                exit(1);
            }
            //update data
            newnode->pid = pid;
            strcpy (newnode->input_string , copy_input_string);
            newnode->next_link = NULL;

            //printf("[%d]\t stopped\t %s\n",temp->pid,temp->input_string);

            //perform insert first operation
            newnode->next_link = head;
            head = newnode;  
        }
    } 
    else if(sig_num == SIGCHLD) {

        //use waitpid to clear the resources
        pid_t cpid;
        int status;

        while ((cpid = waitpid (-1, &status, WNOHANG | WUNTRACED)) > 0)  {

            if (WIFSTOPPED(status)) {
                //child stopped ->already added to list
            
            } else if (WIFEXITED(status) || WIFSIGNALED(status)) {

                //child terminated -> remove from the list if present
            }
        }
    }
    
}

