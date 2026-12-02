# AI Usage Log

**Project:** RTOS Task Scheduler with Process Lifecycle States and Gantt Chart
**Group 11 "Tripple Core":** Shimla Sinha, Bishakha Chanda, Farzana Rahman Riya
**AI tool used:** Claude (Anthropic)

## How AI was used

I am a beginner in OS projects, so I used Claude as a step-by-step guide.
Claude explained each part with simple examples. Claude wrote most of the C code.
I typed or pasted the code into my own Ubuntu machine, compiled it, ran it,
and checked the output against hand calculations.

## Log

| Step | What I asked | What AI gave | What I did myself |
| --- | --- | --- | --- |
| 1 | What the project topic means | Hospital analogy (doctor = CPU, patient = task) and a list of requirements | Read it and matched it with the sir's project PDF |
| 2 | How to set up | Linux terminal, nano and gcc commands | Set up Ubuntu in VirtualBox, used nano, compiled with gcc |
| 3 | Task structure | `struct task` and a program to print 3 tasks | Wrote and ran it |
| 4 | Which task should run each tick | Tick loop with priority and preemption | Pasted, compiled, ran, and traced the output by hand |
| 5 | Task states and results | 5 states, finish, turnaround, waiting, Gantt chart, context switch count | Ran it and compared with my hand table |
| 6 | Input and validation | `scanf` with `while` checks, step-by-step mode | Tested wrong input such as negative burst |
| 7 | Round Robin | Quantum logic for equal priority tasks | Ran tests t4, t5, t6 and traced them by hand |
| 8 | I/O and interrupts | WAITING state, I/O completion and timer messages | Ran test t7 and traced it by hand |
| 9 | Mutex and priority inversion | Mutex, inversion demo, priority inheritance | Ran tests t8 and t9 and compared the two results |
| 10 | Test cases | 10 test inputs and expected outputs | Ran all tests and checked them |
| 11 | Project files | Makefile and README text | Created the folders and files and ran make |

## Other help

- I read the Lab 4 manual's Round Robin idea (quantum, back of the queue).
  The lab code is C++, so it was not copied. Our code is plain C.

## What AI did not do

- AI did not run my tests on my machine. I ran all tests myself.
- AI did not submit or upload anything for me.

## What I learned (my own words)

- The scheduler checks all tasks every tick and gives the CPU to the most important ready task.
- Preemption means a more important task that arrives can take the CPU from the running task.
- Priority inversion happens when a low priority task holds a mutex and a high priority task has to wait for it.
- Priority inheritance fixes this by giving the low priority task the higher priority until it releases the mutex.
