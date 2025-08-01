#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    char buffer[100];
    int bytesRead, fileDescriptor;

    // Open file for reading
    fileDescriptor = open(argv[1], O_RDONLY);
    if (fileDescriptor == -1) {
        printf("Error: File '%s' not found.\n", argv[1]);
        return 1;
    }

    // Read data from the file
    while ((bytesRead = read(fileDescriptor, buffer, sizeof(buffer))) > 0) {
        // Write data to standard output (1)
        write(1, buffer, bytesRead);
    }

    // Close file
    close(fileDescriptor);

    return 0;
}
