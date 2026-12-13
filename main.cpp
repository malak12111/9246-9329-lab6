#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>
#include <string>
#include <sstream>
#include <deque>
#include <algorithm>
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
SimulationResult SPN(std::vector<Process> processes, int lastInstant) {
    SimulationResult result;
    int n = processes.size();
    int t = 0;
    int done = 0;
    result.processes = processes;//prepare process and timelines
    for (int i = 0; i < n; i++) {
        result.processes[i].remaining = result.processes[i].service;
        result.processes[i].firstStart = -1;
        result.processes[i].finish = -1;
        result.timeline.push_back(std::string(lastInstant, ' '));
    }
    while (done < n) {    //complete all processes
        int spIdx = -1; 
        for (int i = 0; i < n; i++) { //find shortest process
            if (result.processes[i].arrival <= t && result.processes[i].finish == -1) 
                if (spIdx == -1 || result.processes[i].service < result.processes[spIdx].service) 
                    spIdx = i;   
        }
        if (spIdx == -1) {  //if no process ready move to the next time unit
            t++;
            continue;
        }

        // The selected process starts running
        int st = t;
        int ft = t + result.processes[spIdx].service;
        result.processes[spIdx].firstStart = st;
        while (t < ft) { //run selected process until it finishes
            for (int i = 0; i < n; i++) {  //mark all arrived unfinished processes as waiting
                if (result.processes[i].arrival <= t && result.processes[i].finish == -1) 
                    if (t < lastInstant) 
                        result.timeline[i][t] = '.';
                
            }

            if (t < lastInstant) //mark the selected process as running
                result.timeline[spIdx][t] = '*';
        
            t++;
        }
        // The selected process has finished
        result.processes[spIdx].finish = ft;
        result.processes[spIdx].remaining = 0;
        done++;
    }

    return result;
}


SimulationResult HRRN(std::vector<Process> processes, int lastInstant) {
    SimulationResult result;
    int n = processes.size();
    int currentTime = 0;
    int completed = 0;
    result.processes = processes;//prepare process and timelines

    for (int i = 0; i < n; i++) {
        result.processes[i].remaining = result.processes[i].service;
        result.processes[i].firstStart = -1;
        result.processes[i].finish = -1;
        result.timeline.push_back(string(lastInstant, ' '));
    }

    while (completed < n) {    //continue all processes
        int hiIdx = -1;
        double hr = -1;
        for (int i = 0; i < n; i++) {  //find the ready process with the highest response ratio
            if (result.processes[i].arrival <= currentTime && result.processes[i].finish == -1) {
                int wt = currentTime - result.processes[i].arrival;
                double rr = (double)(wt + result.processes[i].service) / result.processes[i].service;
                if (rr > hr) {
                    hr = rr;
                    hiIdx = i;
                }
            }
        }

        if (hiIdx == -1) { //if no process ready move to the next time unit
            currentTime++;
            continue;
        }

        // Calculate when the selected process will finish
        int startTime = currentTime;
        int finishTime = currentTime + result.processes[hiIdx].service;
        result.processes[hiIdx].firstStart = startTime;

        while (currentTime < finishTime) { //run selected process until it finishes
            for (int i = 0; i < n; i++) {  //mark ready processes as waiting
                if (result.processes[i].arrival <= currentTime &&result.processes[i].finish == -1) 
                    if (currentTime < lastInstant) 
                        result.timeline[i][currentTime] = '.';
            }

            if (currentTime < lastInstant)//mark selected process as running
                result.timeline[hiIdx][currentTime] = '*';
            currentTime++;
        }
        // The selected process has finished
        result.processes[hiIdx].finish = finishTime;
        result.processes[hiIdx].remaining = 0;
        completed++;
    }
    return result;
}

SimulationResult Aging(vector<Process> processes, int lastInstant, int quantum) {
    SimulationResult result;
    int n = processes.size();
    int now = 0;
    int np = 0;
    result.processes = processes;
    for (int i = 0; i < n; i++) {//prepare process and timelines
        result.processes[i].initialPriority = result.processes[i].priority;
        result.processes[i].priority = result.processes[i].initialPriority;
        result.processes[i].firstStart = -1;
        result.timeline.push_back(string(lastInstant, ' '));
    }
    deque<int> rq;// Processes waiting for the CPU
    int cp = -1;//running process now
    while (now < lastInstant) {
        while (np < n && result.processes[np].arrival <= now) {//newly arrived processes added to the ready queue
            rq.push_back(np);
            np++;
        }

        if (cp != -1)//reset the current process to its initial priority
            result.processes[cp].priority = result.processes[cp].initialPriority;
        
        for (int i = 0; i < (int)rq.size(); i++) {// increase the priority of every ready process
            int idx = rq[i];
            result.processes[idx].priority++;
        }

        int sp = -1;//find the ready process with the highest priority
        int hp = -1;
        for (int i = 0; i < (int)rq.size(); i++) {
            int idx = rq[i];
            if (sp == -1 || result.processes[idx].priority > hp) {
                hp = result.processes[idx].priority;
                sp = i;
            }
        }

        // Switch if a ready process has equal or higher priority
        // Equal priorities follow round-robin scheduling
        if (sp != -1) {
            if (cp == -1 || hp >= result.processes[cp].priority) {
                if (cp != -1)//return the previous process to the ready queue
                    rq.push_back(cp);              
                cp = rq[sp];//select the highest-priority ready process
                rq.erase(rq.begin() + sp);
            }
        }
        if (cp == -1) {//no process is available
            now++;
            continue;
        }

        if (result.processes[cp].firstStart == -1)//the first execution time is recorded
            result.processes[cp].firstStart = now;
        int rt = min(quantum, lastInstant - now);//run for one quantum
        for (int k = 0; k < rt; k++) {
            for (int i = 0; i < n; i++)// mark waiting processes
                if (result.processes[i].arrival <= now && i != cp) 
                    result.timeline[i][now] = '.';
            result.timeline[cp][now] = '*';//mark the running process
            now++;
        }
    }
    return result;
}







SimulationResult FB2i(vector<Process> processes, int lastInstant) {
    SimulationResult result;
    int n = processes.size();
    int currentTime = 0;
    int completed = 0;
    int nextProcess = 0;
    result.processes = processes;

    for (int i = 0; i < n; i++) {//prepare process and timelines
        result.processes[i].remaining = result.processes[i].service;
        result.processes[i].firstStart = -1;
        result.processes[i].finish = -1;
        result.timeline.push_back(string(lastInstant, ' '));
    }
    vector<deque<int>> qs(1);//priority queues
    vector<int> qu(n, 0); //store how many time units each process used in its current quantum
    int cp = -1;
    int cq = -1;
    while (completed < n) {//newly arrived processes to Q0 added
        while (nextProcess < n && result.processes[nextProcess].arrival <= currentTime) {
            qs[0].push_back(nextProcess);
            nextProcess++;
        }
        if (cp != -1) {//Check whether the current process has finished its quantum
            int q = 1 ;
            for (int i = 0; i < cq; i++) 
                q *= 2;

            if (qu[cp] >= q) {
                bool otherReady = false;//check whether another process is waiting
                for (int i = 0; i < (int)qs.size(); i++) {
                    if (!qs[i].empty()) {
                        otherReady = true;
                        break;
                    }
                }

                if (otherReady) {
                    int nq = cq + 1;              
                    if (nq >= (int)qs.size()) 
                        qs.resize(nq + 1);
                    qs[nq].push_back(cp);
                    qu[cp] = 0;
                    cp = -1;
                }
                else 
                    qu[cp] = 0;//keep the same priority in nobody is waiting
                
            }
        }
        if (cp == -1) {//select the highest-priority process if the CPU is free
            int sq = -1;
            for (int i = 0; i < (int)qs.size(); i++) 
                if (!qs[i].empty()) {
                    sq = i;
                    break;
                }
            if (sq == -1) {// CPU is idle
                currentTime++;
                continue;
            }
            cq = sq;
            cp = qs[cq].front();
            qs[cq].pop_front();
            if (result.processes[cp].firstStart == -1) 
                result.processes[cp].firstStart = currentTime;
            
        }

        for (int i = 0; i < n; i++)//mark waiting processes
            if (result.processes[i].arrival <= currentTime && result.processes[i].finish == -1) 
                if (currentTime < lastInstant) 
                    result.timeline[i][currentTime] = '.';       
        
        if (currentTime < lastInstant)//mark the running process
            result.timeline[cp][currentTime] = '*';
        
        result.processes[cp].remaining--;//execute for one time unit
        qu[cp]++;
        currentTime++;

        if (result.processes[cp].remaining == 0) {//check whether the process has finished
            result.processes[cp].finish = currentTime;
            completed++;
            cp = -1;
        }
    }
    return result;
}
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

    for (int i = 0; i < 6 + 2 * (lastInstant + 1); i++)
        cout << "-";
    cout << endl;

    for (int i = 0; i < n; i++) {
        cout << result.processes[i].name << "     ";
        for (int y = 0; y < lastInstant; y++) 
            cout << "|" << result.timeline[i][y];
        cout << "| " << endl;
    }

    for (int i = 0; i < 6 + 2 * (lastInstant + 1); i++)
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

   bool agging = false;

    for (int i = 0; i < policies.size(); i++) {
        if (policies[i].id == 8) {
            agging = true;
            break;
        }
    }
        // read descriptions of processes
    for (int i = 0; i < processCount; i++) {
        Process p;
        char comma;
        int thirdValue;
        cin >> p.name >> comma >> p.arrival >> comma >> thirdValue;
        if (agging) {
            // For Aging, the third value is the initial priority
            p.priority = thirdValue;
            p.initialPriority = thirdValue;
            p.service = 0;
            p.remaining = 0;
        }
        else {
            // For the other algorithms, it is the service time
            p.service = thirdValue;
            p.remaining = p.service;
            p.priority = 0;
            p.initialPriority = 0;
        }
        p.firstStart = -1;
        p.finish = -1;
        processes.push_back(p);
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

    else if (policies[i].id == 3) {
        SimulationResult result = SPN(processes, lastInstant);

        if (mode == "stats") {
            displayStats("SPN", result);
        }
        else {
            displayTrace("SPN", result, lastInstant);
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

    else if (policies[i].id == 5) {
        SimulationResult result = HRRN(processes, lastInstant);

        if (mode == "stats") {
            displayStats("HRRN", result);
        }
        else {
            displayTrace("HRRN", result, lastInstant);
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

    else if (policies[i].id == 7) {
        SimulationResult result = FB2i(processes, lastInstant);

        if (mode == "stats") {
            displayStats("FB-2i", result);
        }
        else {
            displayTrace("FB-2i", result, lastInstant);
        }
    }

    else if (policies[i].id == 8) {
        SimulationResult result = Aging(processes, lastInstant, policies[i].parameter);

        if (mode == "trace") {
            displayTrace("Aging", result, lastInstant);
        }
    }
}

    return 0;
}

