#include "main.h"

char prompt[20] = "minishell$";
char input_string[50];

int main() {

    system("clear");
    scan_input(prompt, input_string);
}
