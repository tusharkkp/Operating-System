#include <iostream>
#include <algorithm>
using namespace std;

struct Process
{
    int pid, at, bt, priority;
    int ct, tat, wt;
};

int main()
{
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    Process p[10];

    for (int i = 0; i < n; i++)
    {
        p[i].pid = i + 1;

        cout << "Enter Arrival Time, Burst Time and Priority for P"
             << i + 1 << ": ";
        cin >> p[i].at >> p[i].bt >> p[i].priority;
    }

    int time = 0;
    int completed = 0;

    while (completed < n)
    {
        int idx = -1;
        int highest = 9999;

        // Find process with highest priority
        for (int i = 0; i < n; i++)
        {
            if (p[i].at <= time && p[i].ct == 0)
            {
                if (p[i].priority < highest)
                {
                    highest = p[i].priority;
                    idx = i;
                }
            }
        }

        if (idx == -1)
        {
            time++;
            continue;
        }

        // Execute process
        time += p[idx].bt;

        p[idx].ct = time;
        p[idx].tat = p[idx].ct - p[idx].at;
        p[idx].wt = p[idx].tat - p[idx].bt;

        completed++;
    }

    cout << "\nPID\tAT\tBT\tPriority\tCT\tTAT\tWT\n";

    for (int i = 0; i < n; i++)
    {
        cout << p[i].pid << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].priority << "\t\t"
             << p[i].ct << "\t"
             << p[i].tat << "\t"
             << p[i].wt << endl;
    }

    return 0;
}
