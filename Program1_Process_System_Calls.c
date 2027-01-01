#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        return 1;
    }
    else if (pid == 0) {
        printf("Child process: %d\n", getpid());
        fflush(stdout);
        execlp("echo", "echo", "Exec successful", NULL);
        perror("Exec failed");
        exit(1);
    }
    else {
        wait(NULL);
        printf("Parent process: %d\n", getpid());
        printf("Child process terminated\n");
    }
    return 0;
}
