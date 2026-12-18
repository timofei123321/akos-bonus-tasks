#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <sys/signalfd.h>
#include <unistd.h>
#include <stdio.h>

int main(void) {
    // TODO: implement the task from README.md.
    sigset_t mask;
    sigemptyset(&mask);
    sigaddset(&mask, SIGUSR1);
    sigaddset(&mask, SIGTERM);
    if (sigprocmask(SIG_BLOCK, &mask, NULL) == -1) {
        return 1;
    }
    int fd = signalfd(-1, &mask, 0);
    if (fd == -1) {
        return 1;
    }
    printf("%d\n", getpid());
    fflush(stdout);
    int signal_counter = 0;
    struct signalfd_siginfo signal_info;
    while (read(fd, &signal_info, sizeof(signal_info)) == sizeof(signal_info)) {
        if (signal_info.ssi_signo == SIGUSR1) {
            ++signal_counter;
            printf("%d\n", signal_counter);
            fflush(stdout);
        }
        if (signal_info.ssi_signo == SIGTERM) {
            close(fd);
            return 0;
        }
    }
    close(fd);
    return 1;
}
