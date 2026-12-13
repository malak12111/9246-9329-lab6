# CPU Scheduling Simulator – Lab 6

## 1. Introduction

This project implements a CPU Scheduling Simulator in C++. It simulates different CPU scheduling algorithms and displays either a visual timeline of process execution or scheduling statistics.

The program supports the following scheduling algorithms:

1. **FCFS (First Come First Serve):** Executes processes in the order they arrive.
2. **RR (Round Robin):** Gives each process a fixed time quantum in a circular order.
3. **SPN (Shortest Process Next):** Selects the ready process with the shortest service time. It is non-preemptive.
4. **SRT (Shortest Remaining Time):** Selects the process with the shortest remaining service time.
5. **HRRN (Highest Response Ratio Next):** Selects the ready process with the highest response ratio.
6. **FB-1 (Feedback):** Uses multiple priority queues with a time quantum of 1.
7. **FB-2i (Feedback):** Uses multiple priority queues with exponentially increasing time quanta.
8. **Aging:** Increases the priorities of waiting processes to prevent starvation, while giving equal-priority processes round-robin service.

## 2. Requirements

To compile and run the program, you need:

- A C++ compiler such as `g++`.
- The source code file `main.cpp`.
- The provided Makefile.

## 3. Compilation

Open a terminal in the project directory and run:

```bash
make
```

The Makefile compiles `main.cpp` and generates an executable named `lab6`.

The Makefile contains:

```makefile
lab6: main.cpp
	g++ main.cpp -o lab6
```


## 4. Running the Program

The program reads input from standard input (stdin). You can provide an input file using input redirection.

The general command is:

```bash
./lab6 < input.txt
```

For example:

```bash
./lab6 < testcases/01a-input.txt
```

The output will be displayed in the terminal.

To compare the program's output with an expected output file, use:

```bash
./lab6 < testcases/01a-input.txt | diff - testcases/01a-output.txt
```

If the command produces no output, the program's output matches the expected output.