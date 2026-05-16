#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

#define MEM_BUFFER 32

int main(int argc, char *argv[]) {
    printf("abg-cp copying started...\n");

    if (argc == 1) {
        printf("%s: Missing source file argument\n", argv[0]);
        return 1;
    }

    if (argc == 2) {
        printf("%s: Missing target file for source: '%s'\n", argv[0], argv[1]);
        return 1;
    }

    char mem[MEM_BUFFER];
    ssize_t buffBytes;

    int src_file_desc = open(argv[1], O_RDONLY);

    if (src_file_desc == -1) {
        perror("Failed to open source file");
        return 1;
    }

    printf("Source file descriptor: %d\n", src_file_desc);

    int target_file_desc = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);

     if (target_file_desc == -1) {
        perror("Failed to open target file");
        close(src_file_desc);
        return 1;
    }

    printf("Target file descriptor: %d\n", target_file_desc);

    while ((buffBytes = read(src_file_desc, mem, MEM_BUFFER)) > 0) {
        ssize_t bytes_written = write(target_file_desc, mem, buffBytes);

        if (bytes_written == -1) {
            perror("Failed to write to target file");
            close(src_file_desc);
            close(target_file_desc);
            return 1;
        }
    }    

    if (buffBytes == -1) {
        perror("Failed to read source file");
        close(src_file_desc);
        return 1;
    }    

    close(src_file_desc);
    close(target_file_desc);

    printf("Copying complete to: %s\n", argv[2]);
    return 0;
}