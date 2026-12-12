#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>
#include <string>
#include <sstream>
#include <iomanip>
using namespace std;
// Represents one process in our CPU scheduling simulation
struct Process {
    char name;          // Process name
    int arrival;        // Time when the process arrives
    int service;        // Total CPU time required
    int remaining;      // CPU time still required
    int firstStart;     // First time the process gets the CPU
    int finish;         // Time when the process finishes
    int priority;       // Initial priority (used by Aging)
    int initialPriority = 0;
};
struct Policy {
    int id;
    int parameter;
};
struct SimulationResult {
    vector<Process> processes;
    vector<string> timeline;
};

void displayStats(string policyName, SimulationResult result) {
    int n = result.processes.size();
    double totalTurnaround = 0;
    double totalNormalizedTurnaround = 0;

    cout << policyName << endl;

    cout << "Process    |";
    for (int i = 0; i < n; i++) 
        cout << "  " << result.processes[i].name << "  |";
    cout << endl;

    cout << "Arrival    |";
    for (int i = 0; i < n; i++) 
        cout << "  " << result.processes[i].arrival << "  |";
    cout << endl;

    cout << "Service    |";
    for (int i = 0; i < n; i++) 
        cout << "  " << result.processes[i].service << "  |";
    cout << " Mean|" << endl;

    cout << "Finish     |";
    for (int i = 0; i < n; i++) 
        cout << "  " << result.processes[i].finish << "  |";
    cout << "-----|" << endl;

    cout << "Turnaround |";
    for (int i = 0; i < n; i++) {
        int turnaround = result.processes[i].finish- result.processes[i].arrival;
        totalTurnaround += turnaround;
        cout << "  " << turnaround << "  |";
    }
    printf("%.2f|\n", totalTurnaround / n);

    cout << "NormTurn   |";
    for (int i = 0; i < n; i++) {

        int turnaround = result.processes[i].finish- result.processes[i].arrival;
        double normalized = (double)turnaround/ result.processes[i].service;
        totalNormalizedTurnaround += normalized;
        printf("%.2f|", normalized);
    }
    printf("%.2f|\n", totalNormalizedTurnaround / n);
}

void displayTrace(string policyName, SimulationResult result,int lastInstant) {
    int n = result.processes.size();
    cout << policyName << "  ";
    for (int t = 0; t <= lastInstant; t++) 
        cout << t % 10 << " ";
    cout << endl;

    for (int i = 0; i < 48; i++) 
        cout << "-";
    cout << endl;

    for (int i = 0; i < n; i++) {
        cout << result.processes[i].name << "     ";
        for (int y = 0; y < lastInstant; y++) 
            cout << "|" << result.timeline[i][y];
        cout << "|" << endl;
    }

    for (int i = 0; i < 48; i++)
        cout << "-";
    cout << endl;
}


    int main() {
    string mode;
    string algorithmLine;
    int lastInstant;
    int processCount;
    vector<Process> processes;
    getline(cin, mode);// read simulation mode
    getline(cin, algorithmLine);// read scheduling algorithm
    cin >> lastInstant;// read last instant in simulation   
    cin >> processCount;//read number of processes
        // read descriptions of processes
    for (int i = 0; i < processCount; i++) {
        Process p;
        char comma;
        cin >> p.name >> comma >> p.arrival >> comma >> p.service;
        // Initialize
        p.remaining=p.service;
        p.firstStart=-1;
        p.finish=-1;
        p.priority=p.service;
        processes.push_back(p);
    }

    vector<Policy> policies;
    string token = "";
    for (int i=0;i<=algorithmLine.length(); i++) {
    if (i==algorithmLine.length() || algorithmLine[i] == ',')//if we reach a comma or the end of the line
    {
        Policy policy;
        int dash=-1;
        for (int i=0;i<token.length();i++) {
            if (token[i]=='-') {
                dash=i;
                break;}
        }
            if (dash!=-1) //dash found
            {
        policy.id=token[dash-1]-'0';//convert the digit character to an integer
        policy.parameter=token[dash+1]-'0';
        }
            else //dash not found so no parameter
            {policy.id=stoi(token);
                policy.parameter=0;
            }
            policies.push_back(policy);
            token = "";
        }
    else {token += algorithmLine[i];//add the current character to the token bec it's not a comma or the end of the line
        }
} 
    return 0;
}
   

