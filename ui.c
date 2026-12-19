#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "namespace.h"
#include "ui.h"

#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[36m"
#define BLUE    "\033[34m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define RED     "\033[31m"
#define DIM     "\033[2m"

static void print_header(void)
{
    if (isatty(STDOUT_FILENO))
        printf("\033[2J\033[H");

    printf(CYAN BOLD);
    printf("  +--------------------------------------------------+\n");
    printf("  |              NAMESPACE HELLO TOOL                |\n");
    printf("  |             Linux System Programming             |\n");
    printf("  +--------------------------------------------------+\n");
    printf(RESET);
    printf("  " GREEN "●" RESET " System ready");
    printf(DIM "  |  C language  |  Linux namespaces" RESET "\n\n");
}

static void print_menu(void)
{
    print_header();
    printf(BOLD "  MAIN MENU\n" RESET);
    printf("  " BLUE "[1]" RESET "  Show host information\n");
    printf("  " BLUE "[2]" RESET "  Run UTS namespace demo\n");
    printf("  " BLUE "[3]" RESET "  Run PID namespace demo\n");
    printf("  " BLUE "[4]" RESET "  Run all namespaces demo (UTS + PID + IPC + NET)\n");
    printf("  " BLUE "[5]" RESET "  About this project\n");
    printf("  " RED  "[6]" RESET "  Exit\n");
    printf(DIM "  ----------------------------------------------------\n" RESET);
    printf("  " BOLD "Select an option: " RESET);
    fflush(stdout);
}

static int read_choice(void)
{
    char line[64];
    char *end;
    long choice;

    if (fgets(line, sizeof(line), stdin) == NULL)
        return 6;

    errno = 0;
    choice = strtol(line, &end, 10);

    if (end == line || errno == ERANGE)
        return -1;

    while (*end != '\0' && isspace((unsigned char)*end))
        end++;

    if (*end != '\0' || choice < 1 || choice > 6)
        return -1;

    return (int)choice;
}

static void print_result(const char *name, int result)
{
    if (result == 0)
        printf("\n  " GREEN BOLD "[SUCCESS]" RESET " %s completed.\n", name);
    else
        printf("\n  " RED BOLD "[FAILED]" RESET " %s could not be completed. Check the error above.\n", name);
}

static void print_about(void)
{
    printf("\n" CYAN BOLD "  ABOUT THE PROJECT\n" RESET);
    printf("  Namespace Hello Tool demonstrates Linux process isolation\n");
    printf("  using the clone() system call and Linux namespaces.\n\n");
    printf("  UTS  - Isolates hostname and domain name.\n");
    printf("  PID  - Gives processes a separate process ID view.\n");
    printf("  IPC  - Isolates System V IPC resources.\n");
    printf("  NET  - Isolates network devices, routes and sockets.\n\n");
    printf(DIM "  Note: the NET namespace is created for demonstration;\n");
    printf("  this program does not configure network interfaces.\n" RESET);
}

static void wait_for_enter(void)
{
    char line[8];

    printf("\n" DIM "  Press Enter to return to the menu..." RESET);
    fflush(stdout);
    (void)fgets(line, sizeof(line), stdin);
}

void run_ui(void)
{
    int choice;

    for (;;) {
        print_menu();
        choice = read_choice();

        switch (choice) {
        case 1:
            printf("\n" CYAN BOLD "  HOST PROCESS INFORMATION\n" RESET);
            print_ns_info("HOST (parent process)");
            break;
        case 2:
            print_result("UTS namespace demo", run_uts_demo());
            break;
        case 3:
            print_result("PID namespace demo", run_pid_demo());
            break;
        case 4:
            print_result("Combined namespaces demo", run_all_demo());
            break;
        case 5:
            print_about();
            break;
        case 6:
            printf("\n  " GREEN BOLD "Goodbye!" RESET " Thanks for using Namespace Hello Tool.\n");
            return;
        default:
            printf("\n  " YELLOW "[INVALID INPUT]" RESET " Enter a number from 1 to 6.\n");
            break;
        }

        wait_for_enter();
    }
}
