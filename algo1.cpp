#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdio>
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

SimulationResult runFFS(vector<Process> processes, int lastInstant) {
    vector<string> timeline(processes.size(), string(lastInstant + 1, ' ')); //initialize the timeline
    int currt = 0;//currenttime
    for (int i = 0; i <processes.size(); i++) {//go through processes in their input order
        if (currt<processes[i].arrival) 
        {    currt=processes[i].arrival;
    }
            for (int t=processes[i].arrival;t<currt && t<=lastInstant; t++) {
            timeline[i][t]='.';//process is waiting
}
        processes[i].firstStart=currt;
            for (int t=currt;t<currt+processes[i].service && t <= lastInstant;t++) {
                timeline[i][t]='*';//the process is running
        }
             currt+=processes[i].service;
            processes[i].finish=currt;
    
    
    }
    SimulationResult result;
    result.timeline=timeline;
    result.processes=processes;
    return result;
}
SimulationResult runR(vector<Process> processes, int lastInstant, int quantum) {
    vector<string> timeline(processes.size(),string(lastInstant + 1,' '));//initialize the timeline
    queue<int> readyque;
    int currt=0;//currenttime
    int comp=0;//completed processes
    int n=processes.size();
    int curp=-1; //currentprocesss
    int quantumRem=0;
    int expiredP=-1; //the process that its quantum is expired
    while (comp<n) {
        for (int i=0;i<n;i++) 
        {if(processes[i].arrival==currt)
            {readyque.push(i);}}
            
        if (expiredP!=-1)//add the process that its quantum expired in the previous iteration 
            {readyque.push(expiredP);
                expiredP=-1;
    }
        if (curp==-1 && !readyque.empty()) //select a process if CPU is free
        {
            curp=readyque.front();
            readyque.pop();
            quantumRem=quantum;
            if (processes[curp].firstStart==-1) {
                processes[curp].firstStart=currt;
            }
    }

        for (int i = 0; i < n; i++) 
        {
            if (processes[i].arrival <= currt &&processes[i].remaining > 0 &&i != curp &&currt <= lastInstant) 
            {  timeline[i][currt] = '.';//waiting processes
    }
}
        if (curp != -1) 
            {if (currt <= lastInstant) 
                {timeline[curp][currt] = '*';//the process is running
        }
                processes[curp].remaining--;
                quantumRem--;}
        currt++;
    if (curp!=-1 &&processes[curp].remaining == 0)//check if process finished
        {processes[curp].finish = currt;
                comp++;
                curp=-1;}
    else if (curp!=-1&&quantumRem==0) //check if quantum expired
        {expiredP=curp;
            curp=-1;
}}
    SimulationResult result;
    result.processes =processes;
    result.timeline= timeline;
    return result;
}
SimulationResult runSRT(vector<Process> processes, int lastInstant) {
    int n = processes.size();
    vector<string> timeline(n, string(lastInstant + 1, ' '));//initialize the timeline
    int currt=0;//current time
    int comp=0;// compelted processes
    while (comp<n) {
        int shortestp = -1;//process with the shortest remaining time
        for (int i = 0; i <n;i++) {
            if (processes[i].arrival <= currt &&
                processes[i].remaining > 0) {
                    if (shortestp == -1 ||processes[i].remaining <processes[shortestp].remaining) 
                    { shortestp = i;
         }}
}

            for (int i = 0; i < n; i++) {
                if (processes[i].arrival <= currt&&processes[i].remaining>0&&i!=shortestp &&currt<=lastInstant) 
                {  timeline[i][currt] = '.';
            }
        }
        if (shortestp != -1) {//the selected process will run
                if (processes[shortestp].firstStart == -1) 
                {  processes[shortestp].firstStart = currt;
        }

                if (currt <= lastInstant) 
                { timeline[shortestp][currt] = '*';
                }

            processes[shortestp].remaining--;
                if (processes[shortestp].remaining == 0)//check if the process has finished
                { processes[shortestp].finish = currt + 1;
                       comp++;
            }
}
    currt++;
    }

    SimulationResult result;
    result.processes = processes;
    result.timeline = timeline;
    return result;
}
SimulationResult runFB1(vector<Process> processes, int lastInstant) {
    int n = processes.size();
    vector<string> timeline(n, string(lastInstant + 1, ' '));
    vector<queue<int>> readyque(1);//ready queues
    int currt=0;//current time
    int comp=0;// compelted processes
    while (comp < n) {
            for (int i = 0;i<n;i++) {
                if (processes[i].arrival == currt) 
                {  readyque[0].push(i);
            }
            }
        
        int selectedQue = -1;//index of the selectd queue
                for (int q = 0; q < readyque.size(); q++) {
                    if (!readyque[q].empty()) {
                    selectedQue = q;
                    break;
        }}
            if (selectedQue == -1) 
            {currt++;
            continue;
        }
        int curp = readyque[selectedQue].front();
        readyque[selectedQue].pop();
        if (processes[curp].firstStart == -1) {
            processes[curp].firstStart = currt;
        }

            for (int i = 0; i < n; i++) {
                if (processes[i].arrival <= currt &&processes[i].remaining > 0 &&i != curp) 
                {
                    timeline[i][currt] = '.';//waiting processes
        }
    }
            if (currt <= lastInstant) 
            {timeline[curp][currt] = '*';
            }
        processes[curp].remaining--;
        currt++; 
            if (processes[curp].remaining == 0)//check if the current process has finished
                {processes[curp].finish=currt;
                comp++;
        }
        else{
           int readyp=0; //flag to check if another process is ready
                for (int i = 0; i < n; i++) {
                    if (i != curp &&processes[i].arrival<=currt &&processes[i].remaining >0) 
                    {
                    readyp=1;
                    break;
            }}
            int nextQue;//index of queue that will store the current process
                if (readyp==1)
                    nextQue=selectedQue+1;
                else
                    nextQue=selectedQue;
            if (nextQue>=readyque.size()) 
            {readyque.push_back(queue<int>());
            }
            readyque[nextQue].push(curp);
    }
}
    SimulationResult result;
    result.processes=processes;
    result.timeline=timeline;
    return result;
}
void displayStats(string policyName, SimulationResult result) {
    int n = result.processes.size();
    double totalTurnaround = 0;
    double totalNormalizedTurnaround = 0;
    cout << policyName << endl;
    cout << "Process    |";
    for (int i = 0; i < n; i++)
        printf("%3c  |", result.processes[i].name);
    cout << endl;

    cout << "Arrival    |";
    for (int i = 0; i < n; i++)
        printf("%3d  |", result.processes[i].arrival);
    cout << endl;

    cout << "Service    |";
    for (int i = 0; i < n; i++) {
        printf("%3d  |", result.processes[i].service);
        
    }
    cout << " Mean|" << endl;

    cout << "Finish     |";
    for (int i = 0; i < n; i++)
        printf("%3d  |", result.processes[i].finish);
    cout << "-----|" << endl;

    cout << "Turnaround |";
    for (int i = 0; i < n; i++) {
        int turnaround =
            result.processes[i].finish - result.processes[i].arrival;

        totalTurnaround += turnaround;
        printf("%3d  |", turnaround);
    }
    printf("%5.2f|\n", totalTurnaround / n);

    cout << "NormTurn   |";
    for (int i = 0; i < n; i++) {
        int turnaround =
            result.processes[i].finish - result.processes[i].arrival;

        double normalized =(double)turnaround / result.processes[i].service;

        totalNormalizedTurnaround += normalized;
        printf("%5.2f|", normalized);
    }
    printf("%5.2f|\n\n", totalNormalizedTurnaround / n);
}

void displayTrace(string policyName, const SimulationResult& result, int lastInstant){
    int n = result.processes.size();
    cout << left << setw(6) << policyName;
            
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
        cout << "| " << endl;
    }

    for (int i = 0; i < 48; i++)
        cout << "-";
    cout << endl<< endl;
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

for (int i = 0; i < policies.size(); i++) {

    if (policies[i].id == 1) {
        SimulationResult result = runFFS(processes, lastInstant);

        if (mode == "trace") {
            displayTrace("FCFS", result, lastInstant);
        }
        else if (mode == "stats") {
            displayStats("FCFS", result);
        }
    }

    else if (policies[i].id == 2) {
        SimulationResult result = runR(processes, lastInstant, policies[i].parameter);

        if (mode == "trace") {
            displayTrace("RR-" + to_string(policies[i].parameter), result, lastInstant);
        }
        else if (mode == "stats") {
            displayStats("RR-" + to_string(policies[i].parameter), result);
        }
    }


    else if (policies[i].id == 4) {
        SimulationResult result = runSRT(processes, lastInstant);

        if (mode == "trace") {
            displayTrace("SRT", result, lastInstant);
        }
        else {
            displayStats("SRT", result);
        }
    }

    

    else if (policies[i].id == 6) {
        SimulationResult result = runFB1(processes, lastInstant);

        if (mode == "trace") {
            displayTrace("FB-1", result, lastInstant);
        }
        else {
            displayStats("FB-1", result);
        }
    }

   

    
}

    return 0;
}
   


// g++ algo1.cpp -o main
// ./lab6 < 10a-input.txt > actual.txt
// diff -u 10a-output.txt actual.txt
