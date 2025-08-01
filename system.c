#include <stdio.h>
#include <stdlib.h>

int main() {
    printf("Executing ls command using system call...\n");

    // Using system() to execute the ls command
    system("dir /a");

    printf("Finished executing ls command.\n");

    return 0;
}
