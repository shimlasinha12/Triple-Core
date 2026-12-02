# RTOS Task Scheduler with Process Lifecycle States and Gantt Chart

**Course:** CSE 322 (OS Lab), Metropolitan University Sylhet
**Instructor:** Khalid
**Group 11 "Tripple Core":**
- Shimla Sinha (242-115-220)
- Bishakha Chanda (242-115-219)
- Farzana Rahman Riya (242-115-246)

## What this project does

A simulated RTOS task scheduler written in C. It runs on a tick-based clock.
On every tick it decides which task gets the CPU, prints the state of all tasks,
and at the end prints a Gantt chart and a summary.

## Features

- Task Control Block (struct) with id, priority, arrival, burst, remaining, state,
  and progress counter (`ran`, our simulated saved program counter)
- 5 states: NEW, READY, RUNNING, WAITING, TERMINATED
- Preemptive priority scheduling (priority 1 = most important)
- Round Robin among tasks with equal priority (user chooses the quantum)
- Simulated timer interrupt (quantum over) and I/O completion interrupt
- Mutex with priority inversion, and priority inheritance as the fix (on/off)
- CPU idle when no task is ready
- State table printed every tick
- Step-by-step mode
- Gantt chart, context switch count, turnaround and waiting time per task
- Input validation (for example, negative burst gives an error)

## How to build and run

Needs GCC and make (tested on Ubuntu in VirtualBox).

    make
    ./scheduler

To run a prepared test file:

    ./scheduler < tests/t1.txt

## Input order

1. Number of tasks (3 to 10)
2. For each task: priority, arrival tick, burst time
3. I/O starts after how many running ticks (0 = no I/O). If not 0, I/O duration
4. Only if the task has no I/O: mutex lock after how many ticks (0 = no mutex).
   If not 0, how many ticks to hold the mutex
5. Quantum (1 to 10)
6. Priority inheritance (1 = on, 0 = off)
7. Step-by-step mode (1 = on, 0 = off)

## Tests

Test files are in the `tests/` folder (t1 to t10).

| Test | What it checks | Expected finish times (T1, T2, T3) | Switches |
| --- | --- | --- | --- |
| t1 | priority preemption | 9, 4, 6 | 3 |
| t2 | different priorities, no preemption | 2, 4, 6 | 2 |
| t3 | CPU idle at the start | 5, 7, 8 | 2 |
| t4 | Round Robin, quantum 2 | 8, 9, 6 | 4 |
| t5 | Round Robin, quantum 1 | 4, 5, 6 | 5 |
| t6 | preemption during Round Robin | 8, 7, 3 | 4 |
| t7 | I/O, interrupts and idle | 7, 5, 14 | 3 |
| t8 | priority inversion (no fix) | 14, 13, 9 | 5 |
| t9 | priority inheritance (fix) | 14, 8, 13 | 5 |
| t10 | invalid input (burst = -5) | error message shown | - |

All expected values were calculated by hand and match the program output.

## Limitations

- Only one mutex.
- A task that does I/O cannot also use the mutex.
- Maximum 10 tasks.
- Typing a letter where a number is expected can make the program loop. Press Ctrl+C.
- The ready queue is an array. Each tick the scheduler scans it and picks the
  highest priority ready task (it behaves like a priority queue but is not a heap).

## AI usage

See AI_USAGE_LOG for how AI help was used.
