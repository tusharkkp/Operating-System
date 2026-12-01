
#include <iostream>
#include <queue>
using namespace std;

int main()
{
    int n, tq;

    cout << "Enter number of processes: ";
    cin >> n;

    int bt[20], rt[20], ct[20], tat[20], wt[20];

    for(int i = 0; i < n; i++)
    {
        cout << "Enter Burst Time of P" << i + 1 << ": ";
        cin >> bt[i];
        rt[i] = bt[i];
    }

    cout << "Enter Time Quantum: ";
    cin >> tq;

    queue<int> q;

    for(int i = 0; i < n; i++)
        q.push(i);

    int time = 0;

    while(!q.empty())
    {
        int i = q.front();
        q.pop();

        if(rt[i] > tq)
        {
            time += tq;
            rt[i] -= tq;
            q.push(i);
        }
        else
        {
            time += rt[i];
            rt[i] = 0;
            ct[i] = time;
        }
    }

    cout << "\nProcess\tBT\tCT\tTAT\tWT\n";

    for(int i = 0; i < n; i++)
    {
        tat[i] = ct[i];
        wt[i] = tat[i] - bt[i];

        cout << "P" << i + 1 << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << endl;
    }

    return 0;
}
