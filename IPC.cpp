
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstring>
using namespace std;

int main()
{
    int fd[2];
    char message[] = "Hello from Parent Process!";
    char buffer[100];

    // Create pipe
    if (pipe(fd) == -1)
    {
        cout << "Pipe creation failed";
        return 1;
    }

    // Create child process
    pid_t pid = fork();

    if (pid < 0)
    {
        cout << "Process creation failed";
        return 1;
    }

    if (pid == 0)
    {
        // Child Process
        close(fd[1]);  // Close write end

        cout << "Child Process Created" << endl;

        read(fd[0], buffer, sizeof(buffer));

        cout << "Child received: " << buffer << endl;

        close(fd[0]);

        cout << "Child Process Terminated" << endl;
        exit(0);
    }
    else
    {
        // Parent Process
        close(fd[0]);  // Close read end

        cout << "Parent Process Created" << endl;

        write(fd[1], message, strlen(message) + 1);

        cout << "Parent sent message to Child" << endl;

        close(fd[1]);

        wait(NULL);  // Wait for child termination

        cout << "Child process completed" << endl;
        cout << "Parent Process Terminated" << endl;
    }

    return 0;
}
