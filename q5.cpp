#include <iostream>
#include <cstdio>
#include <cstring>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

int main() {
    int pipefd[2];
    if (pipe(pipefd) == -1) { perror("pipe"); return 1; }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        close(pipefd[0]);
        close(pipefd[1]);
        return 1;
    }

    if (pid == 0) {                   // child: read
        close(pipefd[1]);
        char buf[100];
        ssize_t n = read(pipefd[0], buf, sizeof(buf) - 1);
        if (n == -1) { perror("read"); close(pipefd[0]); _exit(1); }
        buf[n] = '\0';
        cout << "Child received: " << buf << endl;
        close(pipefd[0]);
        _exit(0);
    }

    close(pipefd[0]);                 // parent: write
    const char *msg = "Hello Child";
    if (write(pipefd[1], msg, strlen(msg)) == -1) perror("write");
    close(pipefd[1]);
    if (wait(NULL) == -1) { perror("wait"); return 1; }
    return 0;
}
