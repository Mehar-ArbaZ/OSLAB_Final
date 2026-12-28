#include <iostream> 
#include <fcntl.h>
 #include <unistd.h>
 #include <cstring>

 #include <cstdio>
 #include <cstdlib>

using namespace std;

int main() { char name[100]; char regno[50]; char record[200]; char buffer[100];

int fd;
ssize_t bytesRead;
int totalBytes = 0;

// Input student details
cout << "Enter student name: ";
cin.getline(name, 100);

cout << "Enter registration number: ";
cin.getline(regno, 50);

// Open file in append mode, create if absent
fd = open("students.txt", O_WRONLY | O_CREAT | O_APPEND, 0644);

if (fd == -1)
{
    perror("Error opening file");
    return 1;
}

// Prepare student record
snprintf(record, sizeof(record), "Name: %s, Registration No: %s\n",
         name, regno);

// Write record into file
size_t len = strlen(record);
size_t written = 0;

while (written < len)
{
    ssize_t result = write(fd, record + written, len - written);

    if (result == -1)
    {
        perror("Error writing to file");
        close(fd);
        return 1;
    }

    written += result;
}

cout << "\nStudent record appended successfully.\n";

// Close file after writing
if (close(fd) == -1)
{
    perror("Error closing file");
    return 1;
}

// Reopen file in read-only mode
fd = open("students.txt", O_RDONLY);

if (fd == -1)
{
    perror("Error reopening file");
    return 1;
}

cout << "\nAll Student Records:\n";
cout << "--------------------------\n";

// Read and display all records
while ((bytesRead = read(fd, buffer, sizeof(buffer))) > 0)
{
    if (write(STDOUT_FILENO, buffer, bytesRead) == -1)
    {
        perror("Error displaying records");
        close(fd);
        return 1;
    }

    totalBytes += bytesRead;
}

if (bytesRead == -1)
{
    perror("Error reading file");
    close(fd);
    return 1;
}

cout << "\n--------------------------\n";
cout << "Total bytes read: " << totalBytes << endl;

// Close file
if (close(fd) == -1)
{
    perror("Error closing file");
    return 1;
}

return 0;

}
