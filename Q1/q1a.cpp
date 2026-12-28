#include <iostream>
 #include <unistd.h>
 #include <sys/wait.h>
 #include <cstdlib>
 #include <cstdio>

using namespace std;

int main() { int choice;
cout << "Select a command:" << endl;
cout << "1. ls -l" << endl;
cout << "2. date" << endl;
cout << "Enter your choice: ";
cin >> choice;

// Validate the choice
if (choice != 1 && choice != 2)
{
    cout << "Invalid choice!" << endl;
    return 1;
}

// Create a child process
pid_t pid = fork();

if (pid < 0)
{
    perror("Fork failed");
    return 1;
}

// Child process
else if (pid == 0)
{
    cout << "\nChild process executing command..." << endl;

    if (choice == 1)
    {
        char *args[] = {
            (char *)"ls",
            (char *)"-l",
            NULL
        };

        execvp("ls", args);
    }
    else if (choice == 2)
    {
        char *args[] = {
            (char *)"date",
            NULL
        };

        execvp("date", args);
    }

    // This executes only if execvp() fails
    perror("Exec failed");
    exit(1);
}

// Parent process
else
{
    int status;

    cout << "\nParent process waiting for child..." << endl;

    if (wait(&status) == -1)
    {
        perror("Wait failed");
        return 1;
    }

    // Check whether child exited normally
    if (WIFEXITED(status))
    {
        cout << "Child exited normally." << endl;
        cout << "Child exit status: "
             << WEXITSTATUS(status) << endl;
    }
    else
    {
        cout << "Child did not exit normally." << endl;
    }
}

return 0;
}
