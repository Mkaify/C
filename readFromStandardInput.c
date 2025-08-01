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

    // Open file for writing, create if not exists, truncate if exists
    fileDescriptor = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (fileDescriptor == -1) {
        printf("Error: Cannot open file '%s' for writing.\n", argv[1]);
        return 1;
    }

    // Read data from standard input (0)
    bytesRead = read(0, buffer, sizeof(buffer));

    // Write data to the file
    write(fileDescriptor, buffer, bytesRead);

    // Close file
    close(fileDescriptor);

    printf("Data written successfully to %s\n", argv[1]);
    return 0;
}
