
#include <iostream>
#include <string>
#include <sstream>
#include <cstdio>
#include <array>
#include <csignal>
#include <cerrno>
#include <cctype>

using namespace std;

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
    } else {
        perror("Error terminating process");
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

void fileManagement() {
    showComingSoon("File and Directory Management");
}

void processCreation() {
    showComingSoon("Process Creation (fork)");
}

void processExecution() {
    showComingSoon("Process Execution (exec)");
}

void processSynchronization() {
    showComingSoon("Process Termination and Synchronization");
}

void filePermissions() {
    showComingSoon("File Permissions Management");
}

void advancedFeatures() {
    showComingSoon("Advanced Features");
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
