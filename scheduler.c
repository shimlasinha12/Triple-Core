#include <stdio.h>

struct task {
    int id;
    int priority;
    int arrival;
    int burst;
    int remaining;
    int finish;
    int state;
    int io_at;
    int io_time;
    int io_left;
    int ran;
    int lock_at;
    int lock_len;
    int held;
    int blocked;
    int eff;
};

void print_state(int s)
{
    if (s == 0) {
        printf("NEW");
    } else if (s == 1) {
        printf("READY");
    } else if (s == 2) {
        printf("RUNNING");
    } else if (s == 3) {
        printf("WAITING");
    } else if (s == 4) {
        printf("TERMINATED");
    }
}

int main()
{
    struct task t[10];
    int n;
    int i;
    int tick;
    int best;
    int last = -1;
    int switches = 0;
    int done = 0;
    int turnaround;
    int waiting;
    int gantt[400];
    int total = 0;
    int mode;
    int key;
    int quantum;
    int used = 0;
    int bestprio;
    int j;
    int k;
    int owner = -1;
    int inherit;
    int w;

    printf("How many tasks (3 to 10): ");
    scanf("%d", &n);
    while (n < 3 || n > 10) {
        printf("Error! Type a number from 3 to 10: ");
        scanf("%d", &n);
    }

    for (i = 0; i < n; i++) {
        t[i].id = i + 1;
        printf("\n--- Task T%d ---\n", t[i].id);

        printf("Priority (1 to 99, 1 = most important): ");
        scanf("%d", &t[i].priority);
        while (t[i].priority < 1 || t[i].priority > 99) {
            printf("Error! Priority must be 1 to 99: ");
            scanf("%d", &t[i].priority);
        }

        printf("Arrival tick (0 to 50): ");
        scanf("%d", &t[i].arrival);
        while (t[i].arrival < 0 || t[i].arrival > 50) {
            printf("Error! Arrival must be 0 to 50: ");
            scanf("%d", &t[i].arrival);
        }

        printf("Burst time (1 to 20): ");
        scanf("%d", &t[i].burst);
        while (t[i].burst < 1 || t[i].burst > 20) {
            printf("Error! Burst must be 1 to 20: ");
            scanf("%d", &t[i].burst);
        }

        printf("I/O starts after how many ticks of running (0 = no I/O): ");
        scanf("%d", &t[i].io_at);
        while (t[i].io_at < 0 || t[i].io_at >= t[i].burst) {
            printf("Error! Must be 0 to %d: ", t[i].burst - 1);
            scanf("%d", &t[i].io_at);
        }

        t[i].io_time = 0;
        if (t[i].io_at > 0) {
            printf("I/O takes how many ticks (1 to 10): ");
            scanf("%d", &t[i].io_time);
            while (t[i].io_time < 1 || t[i].io_time > 10) {
                printf("Error! I/O time must be 1 to 10: ");
                scanf("%d", &t[i].io_time);
            }
        }

        t[i].lock_at = 0;
        t[i].lock_len = 0;
        if (t[i].io_at == 0) {
            printf("Mutex: lock after how many ticks of running (0 = no mutex): ");
            scanf("%d", &t[i].lock_at);
            while (t[i].lock_at < 0 || t[i].lock_at >= t[i].burst) {
                printf("Error! Must be 0 to %d: ", t[i].burst - 1);
                scanf("%d", &t[i].lock_at);
            }
            if (t[i].lock_at > 0) {
                printf("Hold the mutex for how many ticks (1 to %d): ", t[i].burst - t[i].lock_at);
                scanf("%d", &t[i].lock_len);
                while (t[i].lock_len < 1 || t[i].lock_len > t[i].burst - t[i].lock_at) {
                    printf("Error! Must be 1 to %d: ", t[i].burst - t[i].lock_at);
                    scanf("%d", &t[i].lock_len);
                }
            }
        }

        t[i].held = 0;
        t[i].blocked = 0;
        t[i].eff = t[i].priority;
        t[i].io_left = 0;
        t[i].ran = 0;
        t[i].remaining = t[i].burst;
        t[i].finish = 0;
        t[i].state = 0;
    }

    printf("\nQuantum (how many ticks each equal-priority task gets, 1 to 10): ");
    scanf("%d", &quantum);
    while (quantum < 1 || quantum > 10) {
        printf("Error! Quantum must be 1 to 10: ");
        scanf("%d", &quantum);
    }

    printf("\nPriority inheritance? (1 = yes, 0 = no): ");
    scanf("%d", &inherit);
    while (inherit < 0 || inherit > 1) {
        printf("Error! Type 1 or 0: ");
        scanf("%d", &inherit);
    }

    printf("\nStep-by-step mode? (1 = yes, 0 = no): ");
    scanf("%d", &mode);
    while (mode < 0 || mode > 1) {
        printf("Error! Type 1 or 0: ");
        scanf("%d", &mode);
    }
    printf("\n");

    for (tick = 0; done < n; tick++) {
        bestprio = 1000;
        for (i = 0; i < n; i++) {
            if (t[i].arrival <= tick && t[i].remaining > 0 && t[i].io_left == 0 && t[i].blocked == 0) {
                if (t[i].eff < bestprio) {
                    bestprio = t[i].eff;
                }
            }
        }

        best = -1;
        if (bestprio != 1000) {
            if (last != -1 && t[last].remaining > 0 && t[last].io_left == 0 && t[last].blocked == 0 && t[last].eff == bestprio && used < quantum) {
                best = last;
            } else {
                used = 0;
                for (k = 1; k <= n; k++) {
                    j = last + k;
                    if (j >= n) {
                        j = j - n;
                    }
                    if (best == -1 && t[j].arrival <= tick && t[j].remaining > 0 && t[j].io_left == 0 && t[j].blocked == 0 && t[j].eff == bestprio) {
                        best = j;
                    }
                }
            }
            used = used + 1;
        }

        if (best != -1 && last != -1 && best != last) {
            switches = switches + 1;
        }
        if (best != -1) {
            last = best;
        }

        for (i = 0; i < n; i++) {
            if (t[i].arrival > tick) {
                t[i].state = 0;
            } else if (t[i].remaining == 0) {
                t[i].state = 4;
            } else if (t[i].io_left > 0 || t[i].blocked == 1) {
                t[i].state = 3;
            } else if (i == best) {
                t[i].state = 2;
            } else {
                t[i].state = 1;
            }
        }

        printf("Tick %d:  ", tick);
        for (i = 0; i < n; i++) {
            printf("T%d=", t[i].id);
            print_state(t[i].state);
            printf("  ");
        }
        printf("\n");

        for (i = 0; i < n; i++) {
            if (t[i].io_left > 0) {
                t[i].io_left = t[i].io_left - 1;
                if (t[i].io_left == 0) {
                    printf("   >> I/O interrupt: T%d finished I/O, back to READY\n", t[i].id);
                }
            }
        }

        if (best == -1) {
            gantt[tick] = 0;
        } else {
            gantt[tick] = t[best].id;
            t[best].remaining = t[best].remaining - 1;
            t[best].ran = t[best].ran + 1;

            if (owner == best) {
                t[best].held = t[best].held + 1;
                if (t[best].held == t[best].lock_len) {
                    printf("   >> T%d releases the mutex\n", t[best].id);
                    owner = -1;
                    t[best].eff = t[best].priority;
                    w = -1;
                    for (i = 0; i < n; i++) {
                        if (t[i].blocked == 1) {
                            if (w == -1 || t[i].eff < t[w].eff) {
                                w = i;
                            }
                        }
                    }
                    if (w != -1) {
                        t[w].blocked = 0;
                        owner = w;
                        t[w].held = 0;
                        printf("   >> Mutex goes to T%d\n", t[w].id);
                    }
                }
            }

            if (t[best].remaining == 0) {
                t[best].finish = tick + 1;
                done = done + 1;
            } else if (t[best].lock_at > 0 && t[best].ran == t[best].lock_at) {
                if (owner == -1) {
                    owner = best;
                    t[best].held = 0;
                    printf("   >> T%d locks the mutex\n", t[best].id);
                } else {
                    t[best].blocked = 1;
                    printf("   >> T%d wants the mutex but T%d has it, so T%d waits\n", t[best].id, t[owner].id, t[best].id);
                    if (inherit == 1 && t[best].eff < t[owner].eff) {
                        t[owner].eff = t[best].eff;
                        printf("   >> Priority inheritance: T%d now has priority %d\n", t[owner].id, t[owner].eff);
                    }
                }
            } else if (t[best].io_at > 0 && t[best].ran == t[best].io_at) {
                t[best].io_left = t[best].io_time;
                printf("   >> T%d starts I/O (goes to WAITING)\n", t[best].id);
            } else if (used == quantum) {
                printf("   >> Timer interrupt: T%d quantum is over\n", t[best].id);
            }
        }

        if (mode == 1) {
            printf("   Type 1 and press Enter for next tick: ");
            scanf("%d", &key);
        }

        total = total + 1;
    }

    printf("\n--- Summary ---\n");
    for (i = 0; i < n; i++) {
        turnaround = t[i].finish - t[i].arrival;
        waiting = turnaround - t[i].burst;
        printf("T%d: finish=%d  turnaround=%d  waiting=%d\n", t[i].id, t[i].finish, turnaround, waiting);
    }

    printf("\n--- Gantt chart ---\n");
    printf("Time: ");
    for (i = 0; i < total; i++) {
        printf("%d  ", i);
    }
    printf("\nCPU : ");
    for (i = 0; i < total; i++) {
        if (gantt[i] == 0) {
            printf("-- ");
        } else {
            printf("T%d ", gantt[i]);
        }
    }
    printf("\n");

    printf("\nContext switches: %d\n", switches);

    return 0;
}
