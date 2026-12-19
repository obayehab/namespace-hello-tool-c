#include <stdio.h>
#include <unistd.h>
#include "ui.h"

int main(void)
{
    if (geteuid() != 0) {
        fprintf(stderr, "Error: root needed. Run: sudo ./nstool\n");
        return 1;
    }

    run_ui();
    return 0;
}
