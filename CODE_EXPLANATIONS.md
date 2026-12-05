# CODE EXPLANATIONS

This file explains `scheduler.c` part by part. Think of the CPU as one doctor and every task as a patient.

## Part 1: The task struct (lines 3 to 20)

A struct is one folder that keeps many pieces of information about one task. It is our TCB (Task Control Block). Like a patient file in a hospital, every task has its own file.

| Field | Meaning | Hospital example |
|---|---|---|
| id | task number (T1, T2...) | patient number |
| priority | 1 = most important | emergency level |
| arrival | tick when the task arrives | arrival time |
| burst | total CPU time needed | total treatment time |
| remaining | CPU time still left | treatment time left |
| finish | tick when the task finished | discharge time |
| state | 0 NEW, 1 READY, 2 RUNNING, 3 WAITING, 4 TERMINATED | patient status |
| io_at | after how many running ticks the task starts I/O (0 = none) | goes for an X-ray after some treatment |
| io_time | how long the I/O takes | X-ray time |
| io_left | I/O ticks still left | X-ray time left |
| ran | how many ticks the task has run so far (works like a saved program counter) | how much treatment is done |
| lock_at | after how many running ticks it asks for the mutex | wants the only operation room |
| lock_len | how long it keeps the mutex | how long it uses the room |
| held | how many ticks it has held the mutex | time already used in the room |
| blocked | 1 if the task is waiting for the mutex | waiting outside the room |
| eff | effective priority (can change for priority inheritance) | temporary emergency level |

## Part 2: print_state (lines 22 to 35)

The state is stored as a number (0 to 4). The function `print_state` prints the number as a word, for example 2 prints RUNNING. It is a void function, so it only prints and returns nothing.

The five states:
- NEW: the task has not arrived yet
- READY: the task waits for the CPU
- RUNNING: the task uses the CPU
- WAITING: the task waits for I/O or for the mutex
- TERMINATED: the task has finished

## Part 3: Variables in main (lines 39 to 60)

- `t[10]`: the array of task structs (up to 10 tasks)
- `n`: how many tasks the user typed
- `i, j, k`: loop counters
- `tick`: the current time
- `best`: the task that gets the CPU in this tick (-1 means nobody, so the CPU is idle)
- `last`: the task that ran in the previous tick
- `switches`: the number of context switches
- `done`: how many tasks have finished
- `gantt[400]`: remembers which task ran in every tick
- `quantum`: how many ticks equal-priority tasks get in a row
- `used`: how many ticks the current task has used from its quantum
- `bestprio`: the best (smallest) priority number among ready tasks
- `owner`: the task that holds the mutex (-1 means the mutex is free)
- `inherit`: 1 if priority inheritance is on
- `mode`: 1 if step-by-step mode is on

## Part 4: Reading and checking the input (lines 62 to 160)

The program asks for the number of tasks and then, for every task: priority, arrival, burst, I/O and mutex details. After the tasks it asks for the quantum, the inheritance option and the step mode.

Every answer is checked with a `while` loop. If the answer is outside the allowed range (for example a negative burst), the program prints an error and asks again. This is the input validation.

At the end of each task's input the program sets the starting values: remaining = burst, state = 0 (NEW), eff = priority, and the counters = 0.

## Part 5: The tick loop (line 162)

    for (tick = 0; done < n; tick++)

One loop pass is one tick (one unit of time). The loop runs until all tasks have finished (`done == n`).

### 5.1 Find the best priority (lines 163 to 170)
The program checks every task. A task is ready if it has arrived, has work left, is not doing I/O and is not blocked by the mutex. Among the ready tasks it finds the smallest `eff` number (most important).

### 5.2 Choose who runs (lines 172 to 189)
- If the task that ran last (`last`) is still ready, still has the best priority and has not used up its quantum, it keeps the CPU. This is a task that is not interrupted.
- Otherwise `used` becomes 0 and the program scans the tasks in a circle, starting after `last`, and picks the next ready task with the best priority. This circular scan gives Round Robin between equal priorities.
- A task with a better priority automatically wins the scan. This is preemption: a higher priority task takes the CPU from a running task.
- If nobody is ready, `best` stays -1 and the CPU is idle.

### 5.3 Count context switches (lines 191 to 196)
If the task that runs now is different from the task that ran before, one context switch is counted.

### 5.4 Set the states (lines 198 to 210)
- not arrived yet: NEW
- no work left: TERMINATED
- waiting for I/O or the mutex: WAITING
- chosen to run: RUNNING
- all others: READY

### 5.5 Print the state table (lines 212 to 218)
One line per tick, for example `Tick 3:  T1=READY  T2=RUNNING  T3=NEW`.

### 5.6 I/O countdown (lines 220 to 227)
Every task that is doing I/O loses one tick of `io_left`. When it reaches 0, the program prints an I/O interrupt message and the task goes back to READY.

### 5.7 Run the chosen task (lines 229 to 281)
- If nobody runs, the Gantt chart gets 0 (idle).
- Otherwise the running task loses one tick of `remaining` and `ran` increases by one.
- Mutex release: if this task owns the mutex and has held it for `lock_len` ticks, it releases it. Its `eff` goes back to its original priority. The most important blocked task then receives the mutex.
- If `remaining` reaches 0, the task finishes and `finish = tick + 1`.
- Mutex lock: when `ran` equals `lock_at`, the task asks for the mutex. If the mutex is free it takes it. If not, it becomes blocked (WAITING).
- Priority inheritance: if inheritance is on and the blocked task has a better priority than the owner, the owner's `eff` is changed to that better priority. So a medium priority task cannot interrupt the owner, and the owner finishes quickly and releases the mutex.
- I/O start: when `ran` equals `io_at`, the task starts I/O and goes to WAITING.
- Timer interrupt: when the task has used its whole quantum, the program prints a timer interrupt message.

### 5.8 Step mode (lines 283 to 286)
If step mode is on, the program waits for the user to type 1 and press Enter before the next tick.

## Part 6: The summary (lines 291 to 296)

- turnaround = finish - arrival
- waiting = turnaround - burst

## Part 7: The Gantt chart (lines 298 to 311)

The program prints the time row and the CPU row. `T1`, `T2`... show which task ran in each tick and `--` means the CPU was idle.

## Part 8: Context switches (line 313)

The last line prints the total number of context switches counted in Part 5.3.
