#include "main.h"

extern char *argv[30];
void execute_external_commands(char *input_string) {

    // int j = 0;
    // printf("After storing into 2D array\n");
    // while(argv[j] != NULL) {
    //     printf("%s \n", argv[j++]);
    // }

    int res = execvp(argv[0], argv);

    if(res == -1) {
        perror("execvp");
    }

}