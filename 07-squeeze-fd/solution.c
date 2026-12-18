#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <unistd.h>
#include <stdio.h>

int main(void) {
    // TODO: implement the task from README.md.
    char buffer[4096];
    int space_element = 0;
    while (1) {
        ssize_t byte_quantity = read(STDIN_FILENO, buffer, sizeof(buffer));
        if (byte_quantity < 0) {
            if (errno == EINTR) {
                continue;
            }
            perror("read");
            return 1;
        }
        if (byte_quantity == 0) {
            break;
        }
        ssize_t bytes_after_del = 0;
        for (ssize_t i = 0; i < byte_quantity; ++i) {
            if (buffer[i] == ' ') {
                if (space_element) {
                    continue;
                }
                space_element = 1;
            } else {
                space_element = 0;
            }
            buffer[bytes_after_del++] = buffer[i];
        }
        ssize_t written_bytes = 0;
        while (written_bytes < bytes_after_del) {
            ssize_t curr = write(STDOUT_FILENO, buffer + written_bytes, bytes_after_del - written_bytes);
            if (curr < 0) {
                if (errno == EINTR) {
                    continue;
                }
                perror("write");
                return 1;
            }
            if (curr == 0) {
                return 1;
            }
            written_bytes += curr;
        }
    }
    return 0;
}
