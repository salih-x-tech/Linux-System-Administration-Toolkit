# Linux System Administration and Process Management Toolkit

A menu-driven Linux system administration application developed in **C++17**. This project demonstrates essential Linux commands, file management, process management, POSIX system calls, and process synchronization in one integrated application.

## Features

### 1. System Information and Monitoring
- Display current username and operating system information.
- Show date and time.
- Monitor CPU, memory, disk usage, and system uptime.

### 2. Process Monitoring and Management
- List running processes.
- Search processes by name.
- View process details and PID.
- Terminate processes using signals.

### 3. File and Directory Management
- Create files and directories.
- List workspace contents.
- Copy, rename, and delete files.
- Display file information.
- Handle invalid input and file errors.

### 4. Process Creation with fork()
- Create multiple child processes.
- Display parent and child process IDs.
- Execute different tasks in child processes.
- Wait for child process completion.

### 5. Process Execution with exec()
- Execute external Linux programs using `execlp()`.
- Demonstrate process image replacement.
- Handle execution failures.

### 6. Process Termination and Synchronization
- Demonstrate `exit(0)` and `exit(1)`.
- Synchronize processes using `wait()` and `waitpid()`.
- Demonstrate orphan and zombie processes.
- Retrieve child process exit status.

### 7. File Permissions
- Display file permissions.
- Change permissions using `chmod()`.
- Demonstrate permission modes `755`, `644`, and `700`.

### 8. Advanced Features
- Automatic file backup.
- Execution activity logging.
- Integrated workflow demonstrating file creation, permissions, `fork()`, `exec()`, process synchronization, and backup.

## Technologies Used

- C++17
- Linux / POSIX
- GNU C++ Compiler (g++)
- POSIX system calls
- C++ Standard Library and `std::filesystem`

## Requirements

- Linux-based operating system.
- GNU g++ compiler with C++17 support.
- Terminal access.

## Installation and Execution

**1. Clone the repository**

```bash
git clone https://github.com/salih-x-tech/Linux-System-Administration-Toolkit.git
```

**2. Enter the project directory**

```bash
cd Linux-System-Administration-Toolkit
```

**3. Compile the application**

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic src/main.cpp -o toolkit
```

**4. Run the application**

```bash
./toolkit
```

## Project Structure

```text
Linux-System-Administration-Toolkit/
├── src/
│   └── main.cpp
├── workspace/
│   └── .gitkeep
├── .gitignore
└── README.md
```

The application creates additional workspace files, execution logs, and backup directories when needed.

## Important Notes

- File management operations are restricted to the project's `workspace/` directory.
- Process termination should only be performed on processes you own or are authorized to manage.
- The application is designed for Linux environments.

## Author

**Salih Hayat**

- GitHub: [@salih-x-tech](https://github.com/salih-x-tech)
- Project Repository: [Linux-System-Administration-Toolkit](https://github.com/salih-x-tech/Linux-System-Administration-Toolkit)

---

*Developed as an Operating Systems academic project to demonstrate Linux system administration and process management concepts.*
