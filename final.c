#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define BUFFER_SIZE 64

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <output_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytesRead, bytesWritten;
    int in_fd, out_fd;

    // Open the output file for writing
    out_fd = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
    if (out_fd == -1) {
        perror("Error opening output file");
        exit(EXIT_FAILURE);
    }

    printf("Enter data to write to the file (Press Ctrl+D to finish):\n");

    // Read data from standard input (0)
    while ((bytesRead = read(0, buffer, BUFFER_SIZE)) > 0) {
        // Write data to the file
        bytesWritten = write(out_fd, buffer, bytesRead);
        if (bytesWritten != bytesRead) {
            fprintf(stderr, "Error: Writing to file failed.\n");
            close(out_fd);
            exit(EXIT_FAILURE);
        }
    }

    // Close the output file
    close(out_fd);

    // Open the file for reading
    in_fd = open(argv[1], O_RDONLY);
    if (in_fd == -1) {
        perror("Error opening input file for verification");
        exit(EXIT_FAILURE);
    }

    // Read and display the contents of the file
    printf("\nContents of the file '%s':\n", argv[1]);
    while ((bytesRead = read(in_fd, buffer, BUFFER_SIZE)) > 0) {
        write(1, buffer, bytesRead); // Write to standard output (1)
    }

    // Close the input file
    close(in_fd);

    return 0;
}
