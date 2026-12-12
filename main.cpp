#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>
#include <string>
#include <sstream>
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
};
struct Policy {
    int id;
    int parameter;
};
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
   

