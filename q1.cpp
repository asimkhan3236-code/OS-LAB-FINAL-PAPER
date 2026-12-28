

#include <iostream>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
    int choice;
    std::cout << "Choose command (1: ls -l, 2: date): ";
    if (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
        std::cerr << "Invalid choice.\n";
        return 1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        if (choice == 1) {
            char* args[] = {const_cast<char*>("ls"), const_cast<char*>("-l"), nullptr};
            execvp("ls", args);
        } else {
            char* args[] = {const_cast<char*>("date"), nullptr};
            execvp("date", args);
        }
        perror("execvp failed");
        _exit(127);
    }

    int status = 0;
    if (wait(&status) < 0) {
        perror("wait failed");
        return 1;
    }

    if (WIFEXITED(status)) {
        std::cout << "Child exited normally with status: " << WEXITSTATUS(status) << "\n";
    }
    return 0;
}
