# Test Report

**Project:** RTOS Task Scheduler with Process Lifecycle States and Gantt Chart
**Group 11 "Tripple Core"**

## How the tests were run

Each test input is stored in the `tests/` folder.

    make
    ./scheduler < tests/t1.txt

The expected values were calculated by hand first (tracing the Gantt chart tick by
tick) and then compared with the program output.

Formulas used:
- Turnaround time = finish time - arrival time
- Waiting time = turnaround time - burst time

## Results

| Test | Scenario | Expected finish (T1, T2, T3) | Expected Gantt chart | Context switches | Result |
| --- | --- | --- | --- | --- | --- |
| t1 | Priority preemption | 9, 4, 6 | T1 T2 T2 T2 T3 T3 T1 T1 T1 | 3 | PASS |
| t2 | Different priorities, no preemption | 2, 4, 6 | T1 T1 T2 T2 T3 T3 | 2 | PASS |
| t3 | CPU idle at the start | 5, 7, 8 | -- -- T1 T1 T1 T2 T2 T3 | 2 | PASS |
| t4 | Round Robin, quantum 2 | 8, 9, 6 | T1 T1 T2 T2 T3 T3 T1 T1 T2 | 4 | PASS |
| t5 | Round Robin, quantum 1 | 4, 5, 6 | T1 T2 T3 T1 T2 T3 | 5 | PASS |
| t6 | Preemption during Round Robin | 8, 7, 3 | T1 T3 T3 T1 T1 T2 T2 T1 | 4 | PASS |
| t7 | I/O, timer interrupt and idle | 7, 5, 14 | T1 T1 T2 T2 T2 T1 T1 -- -- -- -- -- T3 T3 | 3 | PASS |
| t8 | Priority inversion (no inheritance) | 14, 13, 9 | T1 T1 T1 T2 T3 T3 T3 T3 T3 T1 T1 T2 T2 T1 | 5 | PASS |
| t9 | Priority inheritance (fix) | 14, 8, 13 | T1 T1 T1 T2 T1 T1 T2 T2 T3 T3 T3 T3 T3 T1 | 5 | PASS |
| t10 | Invalid input (burst = -5) | error message | - | - | PASS |

## Turnaround and waiting times

| Test | Turnaround (T1, T2, T3) | Waiting (T1, T2, T3) |
| --- | --- | --- |
| t1 | 9, 3, 4 | 5, 0, 2 |
| t2 | 2, 4, 6 | 0, 2, 4 |
| t3 | 3, 5, 3 | 0, 3, 2 |
| t4 | 8, 9, 6 | 4, 6, 4 |
| t5 | 4, 5, 6 | 2, 3, 4 |
| t6 | 8, 7, 2 | 4, 5, 0 |
| t7 | 7, 5, 2 | 3, 2, 0 |
| t8 | 14, 10, 5 | 8, 7, 0 |
| t9 | 14, 5, 9 | 8, 2, 4 |

## Notes

- t8 and t9 use the same input. Only priority inheritance is different.
  With inheritance the most important task T2 finishes at tick 8 instead of tick 13.
- t10 shows the message "Error! Burst must be 1 to 20:" and then the program continues.
- In t7, T1's waiting time includes the time it spent doing I/O.
