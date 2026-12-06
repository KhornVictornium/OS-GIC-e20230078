# Week 4 — Threads & Multicore Programming

> **Date**: 2026-12-04  
> **Lecturer**: Heng Rathpisey  
> **Slides**: [ch4.pdf](../files/ch4.pdf)

---

## 1. Overview

_Write a one-sentence summary of what this topic is about:_

> Multithreading enables a single process to execute multiple concurrent flows of control within a shared address space, improving responsiveness, resource efficiency, and parallel speedup on multicore hardware.

---

## 2. Key Concepts & Definitions

| Term | Definition (in your own words) |
|------|-------------------------------|
| Thread | The smallest basic unit of CPU utilization within a process, consisting of its own thread ID, program counter, register set, and stack while sharing code, data, and open files with peer threads. |
| Multithreading | Designing a single process to contain multiple threads of execution that run concurrently (and in parallel across multiple CPU cores). |
| User-Level Thread | A thread managed entirely in user space by a thread library without direct kernel awareness or intervention. |
| Kernel-Level Thread | A thread supported, scheduled, and managed directly by the operating system kernel. |
| Many-to-One Model | Maps many user-level threads onto a single kernel thread; fast in user space, but a single blocking system call stalls the entire process and prevents true multicore parallelism. |
| One-to-One Model | Maps each user-level thread directly to its own kernel thread, allowing true parallelism and non-blocking execution when one thread blocks, at the cost of higher kernel creation overhead. |
| Many-to-Many Model | Multiplexes many user-level threads onto a smaller or equal pool of kernel threads, combining flexible thread creation with multicore parallelism. |
| Thread Pool | A pre-created collection of worker threads that wait for incoming tasks from a queue, avoiding repeated thread creation/destruction overhead and bounding total active threads. |
| Thread-Local Storage | Data that is scoped privately to each individual thread (`__thread` / `thread_local`) rather than shared across all threads in the process. |
| Amdahl's Law | A formula ($S \le \frac{1}{S_{serial} + \frac{1 - S_{serial}}{N}}$) showing that the serial portion of a program caps the maximum possible speedup regardless of how many CPU cores ($N$) are added. |
| Data Parallelism | Distributing subsets of the same dataset across multiple cores and running the exact same operation on each subset simultaneously. |
| Task Parallelism | Distributing distinct tasks or functions across multiple cores, where each thread performs a different operation on the same or different data. |

---

## 3. Detailed Notes

### 3.1 Thread Concept — Why Threads?

> **🎣 Hook:** A web browser loads images, renders HTML, and runs JavaScript all at the same time — within a *single process*. If a process can only do one thing at a time, how is this possible?

_Notes:_
* A single-threaded process has only one program counter and one call stack, so it executes one instruction stream at a time.
* A multithreaded process splits work into independent execution paths (e.g., network I/O thread, UI/rendering thread, JS worker thread) inside the same process.
* **Four main benefits of multithreading:**
  1. **Responsiveness:** Interactive apps stay responsive if one thread blocks on slow network/disk I/O.
  2. **Resource Sharing:** Threads share code, global/heap memory, and file descriptors automatically without explicit IPC mechanisms.
  3. **Economy:** Allocating memory and resources for process creation is expensive; creating and context-switching threads is much cheaper.
  4. **Scalability:** Multiple threads in one process can execute simultaneously across multiple physical CPU cores.

> **❓ Questions You Should Be Asking:**
> - **Why not just create more *processes* instead of threads?** Process creation (`fork()`) duplicates page tables and kernel structures, making it slower and more memory-heavy, and processes require explicit IPC (pipes, sockets, shared memory) to communicate.
> - **What do threads share within a process, and what does each thread get its own copy of?**
>   * **Shared:** Code section (text), data section (global/static variables), heap memory, and OS resources (open files, signals).
>   * **Private per thread:** Thread ID, Program Counter (PC), CPU register set, and call stack.
> - **If threads share memory, what new dangers does that introduce?** Concurrent reads and writes to shared mutable memory without synchronization cause race conditions, lost updates, and corrupted state; also, an unhandled crash in one thread can terminate the entire process.

---

### 3.2 Multicore Programming Challenges

> **🎣 Hook:** You buy a shiny 8-core processor, but your program only runs twice as fast. Why doesn't doubling the cores double the speed? What's the ceiling on parallelism?

_Notes:_
* **Concurrency vs. Parallelism:**
  * *Concurrency* allows multiple tasks to make progress (even on 1 core via rapid time-slicing).
  * *Parallelism* executes multiple tasks literally at the same instant across multiple cores.
* **Five Challenges of Multicore Programming:**
  1. **Identifying tasks:** Finding independent areas of an application that can run concurrently.
  2. **Balance:** Ensuring parallel tasks perform roughly equal amounts of useful work so cores do not sit idle.
  3. **Data splitting:** Dividing datasets cleanly across cores so threads operate on separate chunks.
  4. **Data dependency:** Detecting when one task relies on output from another and synchronizing execution order.
  5. **Testing and debugging:** Non-deterministic thread interleavings make race conditions and deadlocks hard to reproduce.

> **❓ Questions You Should Be Asking:**
> - **What are the five key challenges of multicore programming?** Identifying tasks, load balance, data splitting, managing data dependencies, and testing/debugging non-deterministic execution.
> - **How does Amdahl's Law define the limit on speedup from adding cores?** Speedup is bounded by $\text{Speedup} \le \frac{1}{S + \frac{1 - S}{N}}$, where $S$ is the serial fraction and $N$ is the number of cores. As $N \to \infty$, speedup approaches $\frac{1}{S}$.
> - **Is the bottleneck usually the parallel part or the serial part of a program?** The **serial part**—even a 10% serial bottleneck caps maximum theoretical speedup at $1 / 0.10 = 10\times$, even with 1,000 cores.
> - **Why is dividing work evenly across cores (load balancing) so difficult?** Different data chunks can require varying processing time (e.g., complex image regions vs. blank pixels), and OS scheduling or cache misses introduce unpredictable delays.

---

### 3.3 Threading Models

> **🎣 Hook:** The OS manages kernel threads, but your program might create user-level threads that the OS doesn't even know about. How do you map one world to the other — and why does the mapping strategy matter?

_Notes:_
* User threads exist above the kernel and are managed by user-space libraries; kernel threads are scheduled directly by the OS.
* **Three Primary Mapping Models:**
  * **Many-to-One:** Many user threads map to 1 kernel thread (e.g., GNU Portable Threads, older green threads). Fast user-space switching, zero multicore parallelism.
  * **One-to-One:** Each user thread maps to 1 kernel thread. True parallelism and independent blocking, but creating a user thread requires a kernel syscall.
  * **Many-to-Many (and Two-Level Variant):** Multiplexes $M$ user threads onto $N$ kernel threads ($N \le M$). Avoids thread-count limits while running on multiple cores; complex to implement in schedulers.

> **❓ Questions You Should Be Asking:**
> - **In the Many-to-One model, what happens if one user thread blocks on I/O?** Because the kernel only sees a single kernel thread, the kernel puts that entire kernel thread to sleep—blocking **all** other user threads in the process.
> - **Why does the One-to-One model limit the number of threads you can create?** Every user thread allocates kernel-space data structures (kernel stack, task struct/PCB entry), so creating thousands of threads consumes significant kernel memory and scheduler overhead.
> - **Which model gives the best concurrency, and what's the trade-off?** **One-to-One** (and **Many-to-Many**) provide true multicore concurrency; One-to-One trades higher per-thread kernel creation overhead for simplicity and full hardware parallelism, while Many-to-Many trades scheduler complexity for lightweight user threads.
> - **Which model does Linux use? What about Windows?** Both **Linux** (via `clone()` and NPTL) and **Windows** implement the **One-to-One** model.

---

### 3.4 Thread Libraries (Pthreads, Windows, Java)

> **🎣 Hook:** Writing concurrent code means using a thread library — but the API you use on Linux looks completely different from Windows. Is there a universal way to think about threads across platforms?

_Notes:_
* A thread library provides the programmer with an API for creating and managing threads (either entirely in user space or backed by OS system calls).
* **Three Major Thread Libraries:**
  1. **POSIX Pthreads:** Standardized C API (`<pthread.h>`) specified by IEEE POSIX 1003.1c; common on Linux, macOS, and UNIX systems.
  2. **Windows Threads:** Kernel-level API (`CreateThread()`, `WaitForSingleObject()`) in the Win32 API.
  3. **Java Threads:** Built into the JVM (`Thread` class, `Runnable` interface, `ExecutorService`), delegating execution to the underlying host OS thread model.
* **Parent-Child Synchronization:** Unlike processes (`fork()`/`wait()`), threads are peers, but the creator thread typically calls `pthread_join()` to wait for a worker to finish before reading its shared output.

> **❓ Questions You Should Be Asking:**
> - **What is Pthreads — an implementation or a specification?** Pthreads is a **specification** (IEEE POSIX 1003.1c standard) defining behavior and function signatures, not a single implementation; Linux implements it via NPTL (Native POSIX Thread Library).
> - **How does Java's threading model abstract away OS-level threading details?** Java code targets the JVM's unified `Thread` / `Executor` API, and the JVM maps those threads onto the host OS's native threading model (e.g., Pthreads on Linux or Win32 threads on Windows).
> - **What function do you call to create a thread, and what must you pass to it?** `pthread_create(&tid, &attr, start_routine, arg)` — passing a pointer to the `pthread_t` handle, thread attributes (`NULL` for defaults), the entry function `void *(*fn)(void *)`, and a `void *` argument pointer.
> - **How do you wait for a thread to finish, and why would you need to?** Call `pthread_join(tid, &retval)` to block until the target thread terminates, ensuring its shared-memory writes are complete before reading results and reclaiming its thread resources.

---

### 3.5 Implicit Threading (Thread Pools, OpenMP)

> **🎣 Hook:** Manually managing threads is hard and error-prone. What if the runtime or compiler could figure out the threading for you? That's the idea behind implicit threading — but what do you give up in return?

_Notes:_
* **Implicit threading** transfers the creation and management of threads from application developers to compilers and runtime libraries, reducing manual synchronization bugs (in exchange for less fine-grained control over low-level scheduling).
* **Key Implicit Threading Mechanisms:**
  1. **Thread Pools:** Create a fixed number of worker threads at startup that pull tasks from a queue and return to the pool when done.
  2. **OpenMP:** Compiler directives (`#pragma omp parallel`, `#pragma omp parallel for`) for C/C++/Fortran that automatically fork/join threads across loops and parallel regions.
  3. **Grand Central Dispatch (GCD):** Apple's runtime (macOS/iOS) where developers place closures/blocks onto serial or concurrent dispatch queues, and GCD dynamically scales kernel threads.

> **❓ Questions You Should Be Asking:**
> - **Why is creating a new thread for every request a bad idea (and how do thread pools solve it)?** Creating and destroying threads per request wastes CPU time, and unbounded requests can exhaust system memory. Thread pools reuse existing threads (eliminating creation overhead) and cap the maximum concurrent threads.
> - **What does OpenMP do when it sees `#pragma omp parallel`?** It instructs the compiler and runtime to spawn a team of threads (typically matching the number of available CPU cores) that execute the structured block concurrently, joining back together at the end of the block.
> - **When should you use implicit threading vs. explicit thread management?** Use **implicit threading** (thread pools, OpenMP) for server request handling and data-parallel loops; use **explicit threads** when you need custom thread priorities, core affinity, or specialized long-lived control loops.
> - **What is Grand Central Dispatch (GCD) and how does it differ from thread pools?** Instead of manually sizing and submitting tasks to a static thread pool, GCD uses **dispatch queues** (serial and concurrent) and automatically adjusts the backing kernel thread count based on system load and core availability.

---

## 4. Diagrams & Visuals

### Single-threaded vs Multithreaded Process
