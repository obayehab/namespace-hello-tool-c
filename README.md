<div align="center">

# ⚙️ Namespace Hello Tool

**A hands-on Linux namespaces demo, written in C.**

![Language](https://img.shields.io/badge/C-GNU11-A8B9CC?style=flat-square&logo=c&logoColor=111827) ![Platform](https://img.shields.io/badge/Platform-Linux-FCC624?style=flat-square&logo=linux&logoColor=111827) ![Build](https://img.shields.io/badge/Build-GCC_%2B_Make-58A6FF?style=flat-square&logo=gnu&logoColor=white)

[Source code](https://github.com/obayehab/namespace-hello-tool-c) · [Build](#setup-build-and-run) · [How it works](#how-it-works)

</div>

---

A Linux System Programming project that demonstrates process isolation with Linux namespaces using the `clone()` system call.

The program creates child processes inside new namespaces, then displays their hostname, process ID (PID), and namespace identifiers so they can be compared with the host process.

## Features

- Display host process information.
- Demonstrate a new UTS namespace with an isolated hostname.
- Demonstrate a new PID namespace, where the first child process is assigned PID `1`.
- Demonstrate UTS, PID, IPC, and NET namespaces together.
- Terminal menu with input validation and success/failure messages.
- Basic error handling for process creation and child-process completion.

## Linux namespaces demonstrated

| Namespace | What it isolates | Demonstration in this project |
|---|---|---|
| UTS | Hostname and NIS domain name | The UTS demo changes the child hostname to `hello-uts`. |
| PID | Process ID number space | The child process appears as PID `1` inside the new PID namespace. |
| IPC | System V IPC objects and related IPC resources | A new IPC namespace is created in the combined demo. |
| NET | Network devices, network stacks, routes, and sockets | A new network namespace is created in the combined demo. |

The program prints namespace identifiers from `/proc/self/ns/` for the host and child processes. Different identifiers indicate that the processes are in different namespace instances.

## Project structure

```text
namespace-hello-tool-c/
├── main.c          # Program entry point and root-permission check
├── ui.c            # Terminal menu, input handling, and output
├── ui.h            # UI function declarations
├── namespace.c     # clone(), namespace creation, and process information
├── namespace.h     # Namespace function declarations
├── Makefile        # Build and run targets
├── setup_linux.sh  # Installs build tools on Ubuntu/Debian
└── README.md       # Project documentation
```

## How it works

The program follows a small parent/child process flow:

```mermaid
flowchart TD
    A[main.c - check root permissions] --> B[ui.c - show menu]
    B --> C[namespace.c - allocate child stack]
    C --> D[clone with namespace flags]
    D --> E[Child - optional hostname change]
    E --> F[Print PID and namespace IDs]
    F --> G[Parent - waitpid and report status]
```


1. `main.c` checks that the program is running with root privileges.
2. `ui.c` displays the menu and reads the selected option.
3. `namespace.c` allocates a stack for the child and calls `clone()` with the requested namespace flags.
4. The child process optionally changes its hostname, then prints its PID and namespace identifiers.
5. The parent waits for the child with `waitpid()`, checks its exit status, and reports whether the demonstration succeeded.

### Namespace flags used

- `CLONE_NEWUTS` — create a new UTS namespace.
- `CLONE_NEWPID` — create a new PID namespace.
- `CLONE_NEWIPC` — create a new IPC namespace.
- `CLONE_NEWNET` — create a new network namespace.
- `SIGCHLD` — request the child-exit signal so the parent can wait for the child.

The combined demonstration passes the four namespace flags together.

## Requirements

- Linux (Ubuntu or another compatible distribution).
- GCC.
- GNU Make.
- Root privileges to create the demonstrated namespaces.
- On Windows, WSL 2 with an Ubuntu distribution can be used, provided the required namespace operations are supported by the WSL kernel and environment.

## Setup, build, and run

### 1. Clone the repository

```bash
git clone https://github.com/obayehab/namespace-hello-tool-c.git
cd namespace-hello-tool-c
```

If the repository is already cloned, update it:

```bash
git pull origin main
```

### 2. Install build tools

On Ubuntu/Debian:

```bash
sudo apt update
sudo apt install build-essential git
```

Alternatively, run the included setup script:

```bash
chmod +x setup_linux.sh
./setup_linux.sh
```

### 3. Compile

```bash
make
```

To remove the generated executable and rebuild:

```bash
make clean
make
```

### 4. Run

```bash
sudo ./nstool
```

You can also use the Makefile run target:

```bash
make run
```

Root privileges are required. The program checks for them at startup and namespace creation may fail if the environment does not permit the requested operations.

## Menu options

| Option | Action |
|---|---|
| 1 | Show host information |
| 2 | Run the UTS namespace demonstration |
| 3 | Run the PID namespace demonstration |
| 4 | Run the combined UTS + PID + IPC + NET demonstration |
| 5 | Display project information |
| 6 | Exit |

## Expected observations

- **Host information:** displays the current hostname, PID, and UTS/PID/IPC/NET namespace identifiers.
- **UTS demo:** the child hostname becomes `hello-uts`; its UTS namespace identifier differs from the host.
- **PID demo:** the child appears as PID `1` inside its new PID namespace; its PID namespace identifier differs from the host.
- **Combined demo:** the child hostname becomes `hello-all`, its PID is `1`, and all four demonstrated namespace identifiers differ from the host.

The exact PID values and namespace identifiers vary between runs and systems.

## Scope and limitations

This is an educational namespace demonstration tool, not a full container runtime.

- Each demonstration creates a child process, prints information, and exits; it does not launch an interactive shell inside the namespace.
- The combined demo creates a new network namespace but does not configure interfaces, IP addresses, routes, or connectivity.
- The project demonstrates namespace creation and isolation boundaries; it does not provide container management, filesystem isolation, resource limits, or security hardening.

## Team contribution areas

| Files | Responsibility |
|---|---|
| `namespace.c`, `namespace.h` | Namespace creation and process/namespace information |
| `ui.c`, `ui.h` | Terminal interface and menu handling |
| `main.c`, `Makefile`, `setup_linux.sh` | Entry point, build process, and Linux setup |

## Learning objectives

- Understand Linux process isolation.
- Use the `clone()` system call to create child processes.
- Understand UTS, PID, IPC, and NET namespaces.
- Inspect namespace identifiers through the `/proc` filesystem.
- Manage parent/child process execution and status with `waitpid()`.
