# DESIGN

## Project
Our project is an RTOS Task Scheduler. It is a terminal program written in C that simulates which task runs on a single CPU and when.

## Task information (struct)
Every task has one struct. It stores:
- id, priority, arrival time, burst time
- remaining time (how much work is left)
- state (NEW, READY, RUNNING, WAITING, TERMINATED)
- I/O and mutex information

## Tick loop
The program runs one loop. In every tick it does these steps:
1. Find which tasks are ready.
2. Give the CPU to the most important task (priority 1 is the highest).
3. Print the state table of all tasks.
4. Reduce the remaining time of the running task.
5. When a task finishes, its state becomes TERMINATED.

## Ready queue
Ready tasks are kept in an array. In every tick the program scans the array and picks the task with the smallest priority number. Priority 1 means most important.

## Round Robin
When two tasks have the same priority, they take turns using the CPU. Each task runs for one quantum, then the next task gets its turn.

## Preemption
If a new task arrives with a higher priority, the running task is stopped and the new task gets the CPU.

## Output
After the simulation the program prints a summary (waiting time and turnaround time for every task), a Gantt chart, and the number of context switches.
