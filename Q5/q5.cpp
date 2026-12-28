#include <iostream>
 #include <unistd.h>
 #include <sys/wait.h>
 #include <cstring>
 #include <cstdio>
 #include <cstdlib>

using namespace std;

int main() { int fd[2]; char buffer[100];

// Create unnamed pipe
if (pipe(fd) == -1)
{
    perror("Pipe creation failed");
    return 1;
}

// Create child process
pid_t pid = fork();

if (pid < 0)
{
    perror("Fork failed");
    close(fd[0]);
    close(fd[1]);
    return 1;
}

// Child process
if (pid == 0)
{
    // Close write end
    close(fd[1]);

    // Read message from pipe
    ssize_t n = read(fd[0], buffer, sizeof(buffer) - 1);

    if (n == -1)
    {
        perror("Read failed");
        close(fd[0]);
        exit(1);
    }

    buffer[n] = '\0';

    cout << "Child received message: " << buffer << endl;

    // Close read end
    close(fd[0]);

    exit(0);
}

// Parent process
else
{
    // Close read end
    close(fd[0]);

    const char *message = "Hello Child";

    // Write message into pipe
    if (write(fd[1], message, strlen(message)) == -1)
    {
        perror("Write failed");
        close(fd[1]);
        wait(NULL);
        return 1;
    }

    cout << "Parent sent message: " << message << endl;

    // Close write end
    close(fd[1]);

    // Wait for child process
    if (wait(NULL) == -1)
    {
        perror("Wait failed");
        return 1;
    }

    cout << "Parent: Child process completed." << endl;
}

return 0;

}
