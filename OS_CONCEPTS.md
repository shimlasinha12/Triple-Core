# OS CONCEPTS

## 1. TCB (Task Control Block)
A TCB is a data structure that the OS keeps for every task. It stores the task id, priority, current state, remaining burst time and the saved program counter. When a task is stopped and started again later, the OS uses the TCB to continue from the same place.

## 2. Context Switch
A context switch happens when the CPU stops one task and starts another. The OS saves the state of the old task into its TCB and loads the state of the new task. Our program counts every context switch.

## 3. Preemptive vs Non-preemptive
In a non-preemptive scheduler, a running task keeps the CPU until it finishes. In a preemptive scheduler, a task with higher priority can take the CPU from a running task. Our scheduler is preemptive.

## 4. Interrupt
An interrupt is a signal that tells the CPU to stop what it is doing and handle an event. A timer interrupt happens when the quantum ends. An I/O interrupt happens when a task finishes its I/O. The running task is paused, the event is handled, and then the scheduler chooses the next task.

## 5. Priority Inversion
Priority inversion happens when a low priority task holds a mutex and a high priority task needs it. The high priority task has to wait, and a medium priority task can keep running in between.

## 6. Priority Inheritance
Priority inheritance fixes inversion. While the low priority task holds the mutex, it temporarily gets the priority of the waiting high priority task. So the medium task cannot interrupt it, the low task finishes quickly, releases the mutex, and the high priority task runs.
