





// Represents one process in our CPU scheduling simulation
struct Process {
    char name;          // Process name
    int arrival;        // Time when the process arrives
    int service;        // Total CPU time required
    int remaining;      // CPU time still required
    int firstStart;     // First time the process gets the CPU
    int finish;         // Time when the process finishes
    int priority;       // Initial priority (used by Aging)
};

int main() {
    return 0;
}

