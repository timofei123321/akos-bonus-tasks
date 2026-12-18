#define _POSIX_C_SOURCE 200809L
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdio.h>

int main(int argc, char **argv) {
    // TODO: implement the task from README.md.
    if (argc != 2) {
        return 1;
    }
    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        return 1;
    }
    struct stat st;
    if (fstat(fd, &st) == -1) {
        close(fd);
        return 1;
    }
    size_t size = st.st_size;
    if (size == 0) {
        printf("0 0\n");
        close(fd);
        return 0;
    }
    char *file_data = mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (file_data == MAP_FAILED) {
        close(fd);
        return 1;
    }
    close(fd);
    size_t curr_line = 1;
    size_t initial_index = 0;
    size_t found_line = 1;
    size_t found_line_lenght = 0;
    for (size_t i = 0; i < size; ++i) {
        if (file_data[i] == '\n') {
            size_t curr_length = i - initial_index;
            if (curr_length > found_line_lenght) {
                found_line_lenght = curr_length;
                found_line = curr_line;
            }
            initial_index = i + 1;
            ++curr_line;
        }
    }
    if (size - initial_index > found_line_lenght) {
        found_line_lenght = size - initial_index;
        found_line = curr_line;
    }
    printf("%zu %zu\n", found_line, found_line_lenght);
    munmap(file_data, size);
    return 0;
}
