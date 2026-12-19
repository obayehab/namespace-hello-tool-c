#ifndef NAMESPACE_H
#define NAMESPACE_H

/* Print hostname, PID and namespace IDs of this process */
void print_ns_info(const char *label);

/* Demo 1: child in a new UTS namespace (own hostname) */
int run_uts_demo(void);

/* Demo 2: child in a new PID namespace (own process numbers) */
int run_pid_demo(void);

/* Demo 3: child in UTS + PID + IPC + NET namespaces together */
int run_all_demo(void);

#endif
