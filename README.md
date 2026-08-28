# Botnet

A system programming project developed in C as part of a Linux course.

The goal of the project was to build a simplified botnet in a controlled local environment. It was designed as an educational project to practice Linux system programming, process management and network communication.

The project was developed by a team of three students.

## Project

The application is composed of three programs: a controller, a zombie and a labo.

### Controller

The controller acts as a TCP client and connects to a zombie using its IP address and port.

It allows the user to send Bash commands to the zombie and receive the results through the connection.

### Zombie

The zombie acts as a TCP server and waits for controller connections.

For each connection, it creates a new process and starts a Bash shell. The standard input, output and error streams are redirected to the connection so commands can be executed remotely.

The server can handle several controller connections and continues running when a controller disconnects.

### Labo

The labo program provides a local environment for testing the project.

It automatically starts a zombie and a controller on the same machine and manages their execution and termination.

## Main concepts

- C programming
- Linux system calls
- TCP client-server communication
- Process creation with `fork`
- Program execution with `exec`
- File descriptor redirection with `dup2`
- Signal handling
- Process synchronization with `wait` and `waitpid`
- Process termination and cleanup

## Build

The project can be compiled using the provided Makefile:

```bash
make
```

## Technologies

- C
- Linux
- POSIX system calls
- TCP
- Make

## Academic context

This project was developed by a team of three students as part of the Linux system programming course.

It was created for educational purposes in a controlled environment to practice low-level Linux programming and understand how processes and network communication work together.
