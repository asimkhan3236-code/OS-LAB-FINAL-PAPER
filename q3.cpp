#include <iostream>
#include <string>
#include <cstdio>
#include <fcntl.h>
#include <unistd.h>
using namespace std;

int main() {
    string name, reg;
    cout << "Name: ";
    getline(cin, name);
    cout << "Registration No: ";
    getline(cin, reg);
    string record = name + "," + reg + "\n";

    int fd = open("students.txt", O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd == -1) { perror("open"); return 1; }

    ssize_t w = write(fd, record.c_str(), record.size());
    if (w != (ssize_t)record.size()) {
        if (w == -1) perror("write");
        else cerr << "Incomplete write\n";
        close(fd);
        return 1;
    }
    if (close(fd) == -1) { perror("close"); return 1; }

    fd = open("students.txt", O_RDONLY);
    if (fd == -1) { perror("open"); return 1; }

    char buf[128];
    ssize_t n;
    long total = 0;
    cout << "--- Records ---" << endl;
    while ((n = read(fd, buf, sizeof(buf))) > 0) {
        cout.write(buf, n);
        total += n;
    }
    if (n == -1) { perror("read"); close(fd); return 1; }
    if (close(fd) == -1) { perror("close"); return 1; }

    cout << "Total bytes read: " << total << endl;
    return 0;
}
