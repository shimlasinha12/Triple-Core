# USER GUIDE

## How to build
Open the terminal, go to the project folder and run:

    make

This creates a program called `scheduler`.

## How to run with a test file
    ./scheduler < tests/t1.txt

## How to run with your own input
    ./scheduler

Then type the numbers one by one.

## Input order
First: number of tasks (3 to 10).

For every task:
1. priority (1 to 99, 1 is most important)
2. arrival time (0 to 50)
3. burst time (1 to 20)
4. io_at (after how many ticks the task does I/O, 0 means no I/O)
5. if io_at is more than 0: io_time (1 to 10)
6. only if io_at is 0: lock_at (after how many ticks it locks the mutex, 0 means no lock)
7. if lock_at is more than 0: lock_len (how long it holds the mutex)

After all tasks:
- quantum (1 to 10)
- priority inheritance (0 = off, 1 = on)
- step mode (0 = off, 1 = on, press Enter to see the next tick)

## What you will see
- A state table in every tick (NEW, READY, RUNNING, WAITING, TERMINATED)
- Timer and I/O interrupt messages
- A summary with waiting time and turnaround time of every task
- A Gantt chart (`--` means the CPU was idle)
- The number of context switches

## Errors
If you type a wrong number (for example a negative burst time), the program shows an error message and asks again.
Please type only numbers. If you type a letter, the program may keep repeating the error. Press Ctrl+C to stop it.

## How to clean
    make clean
