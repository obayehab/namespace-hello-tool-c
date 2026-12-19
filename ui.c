#include <stdio.h>
#include <stdlib.h>
#include "ui.h"
#include "namespace.h"

#define CLEAR_SCREEN "\033[2J\033[H"

static void print_menu(void)
{
    printf(CLEAR_SCREEN);
    printf("==========================================\n");
    printf("      NAMESPACE HELLO TOOL (Linux / C)\n");
    printf("==========================================\n");
    printf("  1) Show HOST info (no namespace)\n");
    printf("  2) Hello in a new UTS namespace\n");
    printf("  3) Hello in a new PID namespace\n");
    printf("  4) Hello in ALL namespaces\n");
    printf("  5) Exit\n");
    printf("------------------------------------------\n");
    printf("Your choice: ");
    fflush(stdout);
}

static int read_choice(void)
{
    char line[16];

    if (fgets(line, sizeof(line), stdin) == NULL)
        return 5;
    return atoi(line);
}

static void wait_for_enter(void)
{
    char line[16];

    printf("\nPress Enter to continue...");
    fflush(stdout);
    if (fgets(line, sizeof(line), stdin) == NULL)
        return;
}

void run_ui(void)
{
    int choice;

    do {
        print_menu();
        choice = read_choice();
        printf("\n");

        switch (choice) {
        case 1:
            print_ns_info("HOST (parent, no new namespace)");
            break;
        case 2:
            run_uts_demo();
            break;
        case 3:
            run_pid_demo();
            break;
        case 4:
            run_all_demo();
            break;
        case 5:
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid choice, try 1-5.\n");
            break;
        }

        if (choice != 5)
            wait_for_enter();
    } while (choice != 5);
}
