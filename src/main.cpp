
#include <iostream>
#include <string>
#include <sstream>
#include <cstdio>
#include <array>
#include <csignal>
#include <cerrno>
#include <cctype>
#include <filesystem>
#include <fstream>
#include <chrono>
#include <ctime>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>

using namespace std;
namespace fs = std::filesystem;

void logActivity(const string& activity);

// Validate filenames to prevent unsafe paths.
bool isValidFileName(const string& name) {
    if (name.empty() || name == "." || name == "..") {
        return false;
    }

    for (char ch : name) {
        if (!isalnum(static_cast<unsigned char>(ch)) &&
            ch != '.' && ch != '_' && ch != '-') {
            return false;
        }
    }

    return true;
}

// Execute a Linux command and capture its output.
string runCommand(const string& command) {
    array<char, 256> buffer{};
    string result;

    // Open a process to execute the command.
    FILE* pipe = popen(command.c_str(), "r");

    if (pipe == nullptr) {
        return "Error: Unable to execute command.\n";
    }

    // Read command output in chunks.
    while (fgets(buffer.data(), buffer.size(), pipe) != nullptr) {
        result += buffer.data();
    }

    // Close the process and check its exit status.
    int status = pclose(pipe);

    if (status == -1) {
        return "Error: Failed to close command process.\n";
    }

    if (result.empty()) {
        return "No information available.\n";
    }

    return result;
}

// Display a placeholder for modules we will implement later.
void showComingSoon(const string& moduleName) {
    cout << "\n--- " << moduleName << " ---\n";
    cout << "This module will be implemented in a later phase.\n";
}

// Module function declarations and initial implementations.

// Display live Linux system information.
void systemInformation() {
    cout << "\n========== SYSTEM INFORMATION ==========\n";

    cout << "\n[1] Current Username\n";
    cout << runCommand("whoami");

    cout << "\n[2] Operating System\n";
    cout << runCommand("uname -a");

    cout << "\n[3] Current Date and Time\n";
    cout << runCommand("date");

    cout << "\n[4] CPU Information\n";
    cout << runCommand("lscpu | grep -E 'Model name|Architecture|CPU(s):'");

    cout << "\n[5] Memory Usage\n";
    cout << runCommand("free -h");

    cout << "\n[6] Disk Usage\n";
    cout << runCommand("df -h");

    cout << "\n[7] System Uptime\n";
    cout << runCommand("uptime");

    cout << "\n========================================\n";
}

// Display all currently running processes.
void listProcesses() {
    cout << "\n========== RUNNING PROCESSES ==========\n";

    cout << runCommand("ps aux");

    cout << "\n=======================================\n";
}

// Search for a running process by name.
void searchProcess() {
    string processName;

    cout << "\nEnter process name to search: ";
    getline(cin, processName);

    if (processName.empty()) {
        cout << "Error: Process name cannot be empty.\n";
        return;
    }

    // Allow only letters, numbers, spaces, dots, underscores and hyphens.
    for (char ch : processName) {
        if (!isalnum(static_cast<unsigned char>(ch)) &&
            ch != ' ' && ch != '.' && ch != '_' && ch != '-') {
            cout << "Error: Invalid characters in process name.\n";
            return;
        }
    }

    string command = "pgrep -a -f -- '" + processName + "'";

    cout << "\n========== SEARCH RESULTS ==========\n";
    cout << runCommand(command);
    cout << "\n====================================\n";
}

// Display details of a process using its PID.
void viewProcessDetails() {
    int pid;

    cout << "\nEnter Process ID (PID): ";

    if (!(cin >> pid)) {
        cout << "Error: Invalid PID. Enter a numeric value.\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cin.ignore(10000, '\n');

    if (pid <= 0) {
        cout << "Error: PID must be greater than zero.\n";
        return;
    }

    cout << "\n========== PROCESS DETAILS ==========\n";

    string command = "ps -p " + to_string(pid) +
                     " -o pid,ppid,stat,comm,%cpu,%mem";

    cout << runCommand(command);

    cout << "\n=====================================\n";
}

// Terminate a process using its PID.
void terminateProcess() {
    int pid;

    cout << "\nEnter Process ID (PID) to terminate: ";

    if (!(cin >> pid)) {
        cout << "Error: Invalid PID. Enter a numeric value.\n";
        cin.clear();
        cin.ignore(10000, '\n');
        return;
    }

    cin.ignore(10000, '\n');

    if (pid <= 1) {
        cout << "Error: Invalid or protected PID.\n";
        return;
    }

    // Send SIGTERM to request graceful termination.
    if (kill(pid, SIGTERM) == 0) {
        cout << "Termination signal sent successfully to PID "
            << pid << ".\n";

        logActivity("SIGTERM signal sent to PID " + to_string(pid));
    } else {
        perror("Error terminating process");
    }
}

// Create a new file inside the workspace directory.
void createFile() {
    string fileName;

    cout << "\nEnter file name: ";
    getline(cin, fileName);

    if (!isValidFileName(fileName)) {
        cout << "Error: Invalid filename.\n";
        return;
    }

    fs::path filePath = fs::path("workspace") / fileName;

    if (fs::exists(filePath)) {
        cout << "Error: File already exists.\n";
        return;
    }

    ofstream file(filePath);

    if (!file) {
        cout << "Error: Unable to create file.\n";
        return;
    }

    file.close();

    cout << "File created successfully: " << filePath << "\n";
    logActivity("File created: " + fileName);
}

// Create a new directory inside the workspace.
void createDirectory() {
    string directoryName;

    cout << "\nEnter directory name: ";
    getline(cin, directoryName);

    if (!isValidFileName(directoryName)) {
        cout << "Error: Invalid directory name.\n";
        return;
    }

    fs::path directoryPath = fs::path("workspace") / directoryName;

    try {
        if (fs::exists(directoryPath)) {
            cout << "Error: Directory or file already exists.\n";
            return;
        }

        if (fs::create_directory(directoryPath)) {
            cout << "Directory created successfully: "
                << directoryPath << "\n";

            logActivity("Directory created: " + directoryName);
        } else {
            cout << "Error: Unable to create directory.\n";
        }
    }
    catch (const fs::filesystem_error& error) {
        cout << "Filesystem error: " << error.what() << "\n";
    }
}

// Display files and directories inside the workspace.
void listFiles() {
    fs::path workspacePath = "workspace";

    cout << "\n========== WORKSPACE CONTENTS ==========\n";

    try {
        if (!fs::exists(workspacePath) ||
            !fs::is_directory(workspacePath)) {
            cout << "Error: Workspace directory not found.\n";
            return;
        }

        bool isEmpty = true;

        for (const auto& entry : fs::directory_iterator(workspacePath)) {
            isEmpty = false;

            if (entry.is_directory()) {
                cout << "[DIR]  " << entry.path().filename().string() << "\n";
            } else if (entry.is_regular_file()) {
                cout << "[FILE] " << entry.path().filename().string() << "\n";
            }
        }

        if (isEmpty) {
            cout << "Workspace is empty.\n";
        }
    }
    catch (const fs::filesystem_error& error) {
        cout << "Filesystem error: " << error.what() << "\n";
    }

    cout << "========================================\n";
}

// Copy a file inside the workspace directory.
void copyFile() {
    string sourceName;
    string destinationName;

    cout << "\nEnter source filename: ";
    getline(cin, sourceName);

    cout << "Enter destination filename: ";
    getline(cin, destinationName);

    if (!isValidFileName(sourceName) ||
        !isValidFileName(destinationName)) {
        cout << "Error: Invalid filename.\n";
        return;
    }

    fs::path sourcePath = fs::path("workspace") / sourceName;
    fs::path destinationPath = fs::path("workspace") / destinationName;

    try {
        if (!fs::exists(sourcePath) ||
            !fs::is_regular_file(sourcePath)) {
            cout << "Error: Source file does not exist.\n";
            return;
        }

        if (fs::exists(destinationPath)) {
            cout << "Error: Destination already exists.\n";
            return;
        }

        fs::copy_file(sourcePath, destinationPath);

        cout << "File copied successfully.\n";

        logActivity("File copied: " + sourceName +
                    " to " + destinationName);
    }
    catch (const fs::filesystem_error& error) {
        cout << "Filesystem error: " << error.what() << "\n";
    }
}

// Rename a file inside the workspace directory.
void renameFile() {
    string oldName;
    string newName;

    cout << "\nEnter current filename: ";
    getline(cin, oldName);

    cout << "Enter new filename: ";
    getline(cin, newName);

    if (!isValidFileName(oldName) ||
        !isValidFileName(newName)) {
        cout << "Error: Invalid filename.\n";
        return;
    }

    fs::path oldPath = fs::path("workspace") / oldName;
    fs::path newPath = fs::path("workspace") / newName;

    try {
        if (!fs::exists(oldPath) ||
            !fs::is_regular_file(oldPath)) {
            cout << "Error: Source file does not exist.\n";
            return;
        }

        if (fs::exists(newPath)) {
            cout << "Error: New filename already exists.\n";
            return;
        }

        fs::rename(oldPath, newPath);

        cout << "File renamed successfully to: "
            << newName << "\n";

        logActivity("File renamed: " + oldName +
                    " to " + newName);

        logActivity("File renamed: " + oldName +
                    " to " + newName);
    }
    catch (const fs::filesystem_error& error) {
        cout << "Filesystem error: " << error.what() << "\n";
    }
}

// Delete a file from the workspace directory.
void deleteFile() {
    string fileName;
    string confirmation;

    cout << "\nEnter filename to delete: ";
    getline(cin, fileName);

    if (!isValidFileName(fileName)) {
        cout << "Error: Invalid filename.\n";
        return;
    }

    fs::path filePath = fs::path("workspace") / fileName;

    try {
        if (!fs::exists(filePath) ||
            !fs::is_regular_file(filePath)) {
            cout << "Error: File does not exist.\n";
            return;
        }

        cout << "Are you sure you want to delete "
             << fileName << "? (yes/no): ";

        getline(cin, confirmation);

        if (confirmation != "yes") {
            cout << "File deletion cancelled.\n";
            return;
        }

        if (fs::remove(filePath)) {
            cout << "File deleted successfully.\n";

            logActivity("File deleted: " + fileName);
        } else {
            cout << "Error: Unable to delete file.\n";
        }
    }
    catch (const fs::filesystem_error& error) {
        cout << "Filesystem error: " << error.what() << "\n";
    }
}

// Display information about a file in the workspace.
void showFileInfo() {
    string fileName;

    cout << "\nEnter filename: ";
    getline(cin, fileName);

    if (!isValidFileName(fileName)) {
        cout << "Error: Invalid filename.\n";
        return;
    }

    fs::path filePath = fs::path("workspace") / fileName;

    try {
        if (!fs::exists(filePath)) {
            cout << "Error: File or directory not found.\n";
            return;
        }

        cout << "\n========== FILE INFORMATION ==========\n";
        cout << "Name: " << filePath.filename().string() << "\n";

        if (fs::is_regular_file(filePath)) {
            cout << "Type: Regular File\n";
            cout << "Size: " << fs::file_size(filePath)
                 << " bytes\n";
        } else if (fs::is_directory(filePath)) {
            cout << "Type: Directory\n";
        }

        auto modificationTime = fs::last_write_time(filePath);

        auto systemTime = chrono::time_point_cast<chrono::system_clock::duration>(
            modificationTime - fs::file_time_type::clock::now()
            + chrono::system_clock::now()
        );

        time_t convertedTime = chrono::system_clock::to_time_t(systemTime);

        cout << "Last Modified: " << ctime(&convertedTime);

        cout << "======================================\n";
    }
    catch (const fs::filesystem_error& error) {
        cout << "Filesystem error: " << error.what() << "\n";
    }
}

// Process monitoring and management menu.
void processMonitoring() {
    int choice;

    while (true) {
        cout << "\n========== PROCESS MANAGEMENT ==========\n";
        cout << "1. List Running Processes\n";
        cout << "2. Search Process by Name\n";
        cout << "3. View Process Details by PID\n";
        cout << "4. Terminate Process by PID\n";
        cout << "5. Return to Main Menu\n";
        cout << "========================================\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Error: Please enter a valid number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        cin.ignore(10000, '\n');

        switch (choice) {
            case 1:
                listProcesses();
                break;

            case 2:
                searchProcess();
                break;

            case 3:
                viewProcessDetails();
                break;

            case 4:
                terminateProcess();
                break;

            case 5:
                return;

            default:
                cout << "Invalid choice. Please select 1 to 5.\n";
        }
    }
}

// File and directory management menu.
void fileManagement() {
    int choice;

    while (true) {
        cout << "\n====== FILE AND DIRECTORY MANAGEMENT ======\n";
        cout << "1. Create File\n";
        cout << "2. Create Directory\n";
        cout << "3. List Files and Directories\n";
        cout << "4. Copy File\n";
        cout << "5. Rename File\n";
        cout << "6. Delete File\n";
        cout << "7. Show File Information\n";
        cout << "8. Return to Main Menu\n";
        cout << "===========================================\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Error: Please enter a valid number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        cin.ignore(10000, '\n');

        switch (choice) {
            case 1:
                createFile();
                break;

            case 2:
                createDirectory();
                break;

            case 3:
                listFiles();
                break;

            case 4:
                copyFile();
                break;

            case 5:
                renameFile();
                break;

            case 6:
                deleteFile();
                break;

            case 7:
                showFileInfo();
                break;

            case 8:
                return;

            default:
                cout << "Invalid choice. Select 1 to 8.\n";
        }
    }
}

void processCreation() {
    cout << "\n========== PROCESS CREATION WITH FORK ==========\n";

    cout << "Parent Process PID: " << getpid() << "\n";

    // Create exactly two child processes.
    for (int i = 1; i <= 2; i++) {

        pid_t childPID = fork();

        if (childPID < 0) {
            perror("Error creating child process");
            break;
        }

        if (childPID == 0) {
            // Child process
            cout << "\nChild Process " << i << "\n";
            cout << "Child PID: " << getpid() << "\n";
            cout << "Parent PID: " << getppid() << "\n";

            if (i == 1) {
                cout << "Task: Calculating the sum of numbers 1 to 5.\n";

                int sum = 0;

                for (int number = 1; number <= 5; number++) {
                    sum += number;
                }

                cout << "Result: " << sum << "\n";
            } else {
                cout << "Task: Displaying numbers from 1 to 5.\n";

                for (int number = 1; number <= 5; number++) {
                    cout << number << " ";
                }

                cout << "\n";
            }

            cout.flush();
            _exit(0);
        }

        // Parent process
        cout << "Created Child " << i
             << " with PID: " << childPID << "\n";
    }

    // Parent waits for its children to finish.
    for (int i = 1; i <= 2; i++) {
        int status;
        pid_t finishedPID = wait(&status);

        if (finishedPID > 0) {
            cout << "Child PID " << finishedPID
                 << " completed.\n";
        } else {
            perror("Error waiting for child process");
            break;
        }
    }

    cout << "\nAll child processes have been handled.\n";

    logActivity("Process creation demonstration completed.");

    cout << "================================================\n";
}

void processExecution() {
    cout << "\n========== PROCESS EXECUTION WITH EXEC ==========\n";

    cout << "Parent Process PID: " << getpid() << "\n";

    pid_t childPID = fork();

    if (childPID < 0) {
        perror("Error creating child process");
        return;
    }

    if (childPID == 0) {
        // Child process
        cout << "\nChild process created successfully.\n";
        cout << "Child PID: " << getpid() << "\n";

        cout << "\nExecuting Linux ls program using execlp()...\n";
        cout << "Note: A successful exec() replaces the current process program.\n";
        cout << "Therefore, statements after exec() run only if execution fails.\n";
        cout.flush();

        execlp("ls", "ls", "-l", "workspace", nullptr);

        // This line runs only if execlp() fails.
        perror("Error executing ls");
        _exit(1);
    }

    // Parent process
    cout << "Parent is waiting for child PID: "
         << childPID << "\n";

    int status;

    if (waitpid(childPID, &status, 0) == -1) {
        perror("Error waiting for child process");
        return;
    }

    if (WIFEXITED(status)) {
    int exitCode = WEXITSTATUS(status);

    cout << "\nChild exited with status: "
         << exitCode << "\n";

    if (exitCode == 0) {
        logActivity("Process execution using execlp() completed successfully.");
        }
    } else {
        cout << "\nChild did not exit normally.\n";
    }

    cout << "=================================================\n";
}

void processSynchronization() {
    cout << "\n========== PROCESS TERMINATION AND SYNCHRONIZATION ==========\n";

    cout << "\n[1] Demonstrating exit(0)\n";

    pid_t successChild = fork();

    if (successChild < 0) {
        perror("Error creating success child");
        return;
    }

    if (successChild == 0) {
        cout << "Child process is exiting successfully.\n";
        cout.flush();
        exit(0);
    }

    int successStatus;

    if (waitpid(successChild, &successStatus, 0) == -1) {
        perror("Error waiting for success child");
        return;
    }

    if (WIFEXITED(successStatus)) {
        cout << "Child exited with status: "
             << WEXITSTATUS(successStatus) << "\n";
    }

    cout << "\n[2] Demonstrating exit(1)\n";

    pid_t failureChild = fork();

    if (failureChild < 0) {
        perror("Error creating failure child");
        return;
    }

    if (failureChild == 0) {
        cout << "Child process is exiting with failure status.\n";
        cout.flush();
        exit(1);
    }

    int failureStatus;

    if (waitpid(failureChild, &failureStatus, 0) == -1) {
        perror("Error waiting for failure child");
        return;
    }

    if (WIFEXITED(failureStatus)) {
        cout << "Child exited with status: "
             << WEXITSTATUS(failureStatus) << "\n";
    }

        cout << "\n[3] Demonstrating wait()\n";

    pid_t waitChild = fork();

    if (waitChild < 0) {
        perror("Error creating wait child");
        return;
    }

    if (waitChild == 0) {
        cout << "Child process is working...\n";
        cout.flush();
        exit(0);
    }

    int waitStatus;
    pid_t completedChild = wait(&waitStatus);

    if (completedChild == -1) {
        perror("Error waiting for child");
        return;
    }

    cout << "Parent detected completed child PID: "
         << completedChild << "\n";

    if (WIFEXITED(waitStatus)) {
        cout << "Child exit status: "
             << WEXITSTATUS(waitStatus) << "\n";
    }

        cout << "\n[4] Demonstrating Orphan Process\n";

    pid_t orphanParent = fork();

    if (orphanParent < 0) {
        perror("Error creating orphan demonstration process");
        return;
    }

    if (orphanParent == 0) {
        // Intermediate child creates a grandchild.
        pid_t grandchild = fork();

        if (grandchild < 0) {
            perror("Error creating grandchild");
            _exit(1);
        }

        if (grandchild == 0) {
            // Grandchild continues after its original parent exits.
            sleep(2);

            cout << "Orphan process PID: " << getpid() << "\n";
            cout << "New Parent PID: " << getppid() << "\n";
            cout.flush();

            _exit(0);
        }

        cout << "Intermediate child is terminating.\n";
        cout.flush();
        _exit(0);
    }

    int orphanStatus;

    if (waitpid(orphanParent, &orphanStatus, 0) == -1) {
        perror("Error waiting for intermediate child");
        return;
    }

    cout << "Intermediate child has terminated.\n";
    cout << "Waiting briefly for orphan demonstration...\n";

    sleep(3);

        cout << "\n[5] Demonstrating Zombie Process\n";

    pid_t zombieChild = fork();

    if (zombieChild < 0) {
        perror("Error creating zombie child");
        return;
    }

    if (zombieChild == 0) {
        cout << "Child process is terminating now.\n";
        cout.flush();
        _exit(0);
    }

    // Allow the child to terminate without collecting its status.
    sleep(1);

    cout << "Checking child process state before waitpid().\n";

    string command = "ps -o pid,ppid,stat,comm -p "
                     + to_string(zombieChild);

    cout << runCommand(command);

    // Collect the child's exit status and remove the zombie.
    int zombieStatus;

    if (waitpid(zombieChild, &zombieStatus, 0) == -1) {
        perror("Error collecting zombie child");
        return;
    }

    cout << "Child exit status collected successfully.\n";
    cout << "Zombie process has been cleaned up.\n";

        cout << "\n[6] PROCESS TERMINATION CONCEPTS\n";

    cout << "\n1. Normal Termination:\n";
    cout << "A process finishes its task and exits normally.\n";
    cout << "The parent collects its exit status using wait() or waitpid().\n";

    cout << "\n2. Orphan Process:\n";
    cout << "An orphan is a child process whose parent terminates first.\n";
    cout << "It is adopted by another system process.\n";

    cout << "\n3. Zombie Process:\n";
    cout << "A zombie is a terminated child whose exit status has not\n";
    cout << "yet been collected by its parent.\n";
    cout << "The parent removes it by calling wait() or waitpid().\n";

    logActivity("Process termination and synchronization demonstrations completed.");

    cout << "\n==============================================================\n";
}

void filePermissions() {
    cout << "\n========== FILE PERMISSIONS MANAGEMENT ==========\n";

    string fileName;

    cout << "Enter file name inside workspace: ";
    getline(cin, fileName);

    if (!isValidFileName(fileName)) {
        cout << "Error: Invalid file name.\n";
        return;
    }

    fs::path filePath = fs::path("workspace") / fileName;

    struct stat fileInfo {};

    if (stat(filePath.c_str(), &fileInfo) == -1) {
        perror("Error reading file information");
        return;
    }

    if (!S_ISREG(fileInfo.st_mode)) {
    cout << "Error: Permissions can only be changed for regular files.\n";
    return;
}

    cout << "\nCurrent file permissions: "
         << oct << (fileInfo.st_mode & 0777) << dec << "\n";

    cout << "\nSelect permission mode:\n";
    cout << "1. 755 (Owner: rwx, Group: r-x, Others: r-x)\n";
    cout << "2. 644 (Owner: rw-, Group: r--, Others: r--)\n";
    cout << "3. 700 (Owner: rwx, Group: ---, Others: ---)\n";

    int choice;

    cout << "Enter choice: ";

    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Error: Invalid input.\n";
        return;
    }

    cin.ignore(10000, '\n');

    mode_t permission;

    switch (choice) {
        case 1:
            permission = 0755;
            break;

        case 2:
            permission = 0644;
            break;

        case 3:
            permission = 0700;
            break;

        default:
            cout << "Error: Invalid permission choice.\n";
            return;
    }

    if (chmod(filePath.c_str(), permission) == -1) {
        perror("Error changing file permissions");
        return;
    }

    cout << "\nPermissions changed successfully.\n";

    ostringstream permissionText;
    permissionText << oct << (permission & 0777);

    logActivity("Permissions changed for " + fileName +
                " to " + permissionText.str());

    if (stat(filePath.c_str(), &fileInfo) == -1) {
        perror("Error checking updated permissions");
        return;
    }

    cout << "Updated permissions: "
         << oct << (fileInfo.st_mode & 0777) << dec << "\n";

    cout << "=================================================\n";
}



void automaticBackup() {
    cout << "\n========== AUTOMATIC FILE BACKUP ==========\n";

    string fileName;

    cout << "Enter file name inside workspace: ";
    getline(cin, fileName);

    if (!isValidFileName(fileName)) {
        cout << "Error: Invalid file name.\n";
        return;
    }

    fs::path sourcePath = fs::path("workspace") / fileName;

    if (!fs::is_regular_file(sourcePath)) {
        cout << "Error: File does not exist or is not a regular file.\n";
        return;
    }

    fs::path backupDirectory = "workspace/backups";

    try {
        fs::create_directories(backupDirectory);

        auto timestamp = chrono::system_clock::now()
                             .time_since_epoch()
                             .count();

        string backupName = fileName + ".backup." +
                            to_string(timestamp);

        fs::path backupPath = backupDirectory / backupName;

        fs::copy_file(sourcePath, backupPath);

        logActivity("Backup created for " + fileName);
        cout << "\nBackup created successfully.\n";
        cout << "Original file: " << sourcePath << "\n";
        cout << "Backup file: " << backupPath << "\n";
    }
    catch (const fs::filesystem_error& error) {
        cout << "Backup error: " << error.what() << "\n";
    }

    cout << "============================================\n";
}

void logActivity(const string& activity) {
    ofstream logFile("workspace/execution.log", ios::app);

    if (!logFile.is_open()) {
        cout << "Error: Unable to open execution log.\n";
        return;
    }

    auto currentTime = chrono::system_clock::now();
    time_t timeValue = chrono::system_clock::to_time_t(currentTime);

    tm* localTime = localtime(&timeValue);

    if (localTime == nullptr) {
        cout << "Error: Unable to get current time.\n";
        return;
    }

    char timeBuffer[80];

    strftime(
        timeBuffer,
        sizeof(timeBuffer),
        "%Y-%m-%d %H:%M:%S",
        localTime
    );

    logFile << "[" << timeBuffer << "] "
            << activity << "\n";

    cout << "Activity recorded in execution.log.\n";
}

void integrationChallenge() {
    cout << "\n========== INTEGRATION CHALLENGE ==========\n";

    // Step 1: Create StudentRecords directory.
    fs::path directory = "workspace/StudentRecords";

    try {
        fs::create_directories(directory);
        cout << "StudentRecords directory created.\n";
    }
    catch (const fs::filesystem_error& error) {
        cout << "Directory error: " << error.what() << "\n";
        return;
    }

    // Step 2: Create student.txt.
    fs::path studentFile = directory / "student.txt";

    ofstream file(studentFile);

    if (!file.is_open()) {
        cout << "Error: Unable to create student.txt.\n";
        return;
    }

    file << "Student Name: Salih\n";
    file << "Project: Linux System Administration Toolkit\n";
    file.close();

    cout << "student.txt created successfully.\n";

    // Step 3: Set file permission to 644.
    if (chmod(studentFile.c_str(), 0644) == -1) {
        perror("Error setting file permissions");
        return;
    }

    cout << "File permissions set to 644.\n";

    // Step 4: Create a child process.
    pid_t childPID = fork();

    if (childPID < 0) {
        perror("Error creating child process");
        return;
    }

    if (childPID == 0) {
        // Step 5: Execute another Linux program.
        cout << "\nChild process executing cat program...\n";
        cout.flush();

        execlp(
            "cat",
            "cat",
            studentFile.c_str(),
            nullptr
        );

        // Runs only if exec fails.
        perror("Error executing cat");
        _exit(1);
    }

    // Step 6: Parent waits for the child.
    cout << "Parent waiting for child PID: "
         << childPID << "\n";

    int status;

    if (waitpid(childPID, &status, 0) == -1) {
        perror("Error waiting for child");
        return;
    }

    // Step 7: Display final process status.
    if (WIFEXITED(status)) {
        cout << "\nChild exit status: "
             << WEXITSTATUS(status) << "\n";
    } else {
        cout << "\nChild did not exit normally.\n";
        return;
    }

    if (WEXITSTATUS(status) != 0) {
        cout << "Backup skipped because child execution failed.\n";
        return;
    }

    // Step 8: Back up student.txt.
    try {
        fs::path backupDirectory = "workspace/backups";
        fs::create_directories(backupDirectory);

        auto timestamp = chrono::system_clock::now()
                             .time_since_epoch()
                             .count();

        fs::path backupFile = backupDirectory /
            ("student.txt.backup." + to_string(timestamp));

        fs::copy_file(studentFile, backupFile);

        cout << "Student file backed up successfully.\n";
        cout << "Backup location: " << backupFile << "\n";

        logActivity("Integration Challenge completed successfully.");
    }
    catch (const fs::filesystem_error& error) {
        cout << "Backup error: " << error.what() << "\n";
    }

    cout << "==========================================\n";
}

void advancedFeatures() {
    int choice;

    do {
        cout << "\n========== ADVANCED FEATURES ==========\n";
        cout << "1. Automatic File Backup\n";
        cout << "2. View Execution Log\n";
        cout << "3. Integration Challenge\n";
        cout << "4. Return to Main Menu\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Error: Invalid input.\n";
            continue;
        }

        cin.ignore(10000, '\n');

        switch (choice) {
            case 1:
                automaticBackup();
                break;

            case 2: {
                fs::path logPath = "workspace/execution.log";

                if (fs::exists(logPath)) {
                    cout << "\n========== EXECUTION LOG ==========\n";
                    cout << runCommand("cat workspace/execution.log");
                } else {
                    cout << "No execution log found yet.\n";
                }
                break;
            }

            case 3:
                integrationChallenge();
                break;

            case 4:
                cout << "Returning to Main Menu...\n";
                break;

            default:
                cout << "Invalid choice. Select 1-4.\n";
        }

    } while (choice != 4);
}

// Display the application's main menu.
void displayMenu() {
    cout << "\n";
    cout << "============================================\n";
    cout << "   LINUX SYSTEM ADMINISTRATION TOOLKIT\n";
    cout << "============================================\n";

    cout << "1. System Information\n";
    cout << "2. Process Monitoring\n";
    cout << "3. File and Directory Management\n";
    cout << "4. Process Creation (fork)\n";
    cout << "5. Process Execution (exec)\n";
    cout << "6. Process Termination and Synchronization\n";
    cout << "7. File Permissions Management\n";
    cout << "8. Advanced Features\n";
    cout << "9. Exit\n";

    cout << "============================================\n";
}

// Read and validate numeric menu input.
bool readMenuChoice(int& choice) {
    string input;
    cout << "\nEnter your choice: ";

    if (!getline(cin, input)) {
        return false;
    }

    stringstream parser(input);
    string extra;

    if (!(parser >> choice) || (parser >> extra)) {
        return false;
    }

    return true;
}

// Main application entry point.
int main() {

    int choice;

    while (true) {

        displayMenu();

        if (!readMenuChoice(choice)) {
            if (cin.eof()) {
                cout << "\nInput closed. Exiting application.\n";
                break;
            }

            cout << "\nInvalid input! Please enter a number.\n";
            continue;
        }

        switch (choice) {

            case 1:
                systemInformation();
                break;

            case 2:
                processMonitoring();
                break;

            case 3:
                fileManagement();
                break;

            case 4:
                processCreation();
                break;

            case 5:
                processExecution();
                break;

            case 6:
                processSynchronization();
                break;

            case 7:
                filePermissions();
                break;

            case 8:
                advancedFeatures();
                break;

            case 9:
                cout << "\nThank you for using Linux System "
                     << "Administration Toolkit!\n";
                return 0;

            default:
                cout << "\nInvalid choice! Select a number between 1 and 9.\n";
        }
    }

    return 0;
}
