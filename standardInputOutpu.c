// Read data from standard input and write it on standard output:

#include <unistd.h>

int main() {
    char buffer[100];
    int bytesRead;

    // Read data from standard input (0)
    bytesRead = read(0, buffer, sizeof(buffer));

    // Write data to standard output (1)
    write(1, buffer, bytesRead);

    return 0;
}
