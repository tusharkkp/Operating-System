
#include <iostream>
using namespace std;

int main() {
    int n;
    int at[20], bt[20], rt[20], ct[20], tat[20], wt[20];

    cout << "Enter number of processes: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Enter Arrival Time and Burst Time for P" << i + 1 << ": ";
        cin >> at[i] >> bt[i];

        rt[i] = bt[i];  // Remaining time
    }

    int time = 0, completed = 0;

    while (completed < n) {
        int shortest = -1;

        // Find process with shortest remaining time
        for (int i = 0; i < n; i++) {
            if (at[i] <= time && rt[i] > 0) {
                if (shortest == -1 || rt[i] < rt[shortest]) {
                    shortest = i;
                }
            }
        }

        // CPU is idle
        if (shortest == -1) {
            time++;
            continue;
        }

        // Execute process for 1 time unit
        rt[shortest]--;
        time++;

        // Check if process is completed
        if (rt[shortest] == 0) {
            ct[shortest] = time;
            completed++;
        }
    }

    float totalWT = 0, totalTAT = 0;

    cout << "\nProcess\tAT\tBT\tCT\tWT\tTAT\n";

    for (int i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];

        cout << "P" << i + 1 << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << wt[i] << "\t"
             << tat[i] << endl;

        totalWT += wt[i];
        totalTAT += tat[i];
    }

    cout << "\nAverage Waiting Time: " << totalWT / n;
    cout << "\nAverage Turnaround Time: " << totalTAT / n;

    return 0;
}
