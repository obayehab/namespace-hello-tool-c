# Namespace Hello Tool (C)

System Programming project: a small Linux tool that runs a "Hello" child process inside new Linux namespaces (UTS\, PID, IPC, NET).

## Build and run (Linux / WSL)
    sudo apt install build-essential git
    make
    sudo ./nstool        # or : make run

## Files
| File | Owner | Purpose |
|-----|-----|------|
| namespace.h / namespace.c | Person A | namespace logic (clone) |
| ui.h / ui.c | Person B | Text menu |
| main.c, Makefile | Person B | Entry point and build |
