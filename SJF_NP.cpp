
#include <iostream>
using namespace std;

int main() {
    int n;
    int bt[20], wt[20], tat[20], p[20];

    cout << "Enter number of processes: ";
    cin >> n;

    // Input burst time
    for (int i = 0; i < n; i++) {
        p[i] = i + 1;

        cout << "Enter Burst Time for P" << i + 1 << ": ";
        cin >> bt[i];
    }

    // Sort processes according to burst time
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (bt[i] > bt[j]) {
                swap(bt[i], bt[j]);
                swap(p[i], p[j]);
            }
        }
    }

    // Calculate waiting time
    wt[0] = 0;

    for (int i = 1; i < n; i++) {
        wt[i] = wt[i - 1] + bt[i - 1];
    }

    // Calculate turnaround time
    for (int i = 0; i < n; i++) {
        tat[i] = wt[i] + bt[i];
    }

    // Display results
    float totalWT = 0, totalTAT = 0;

    cout << "\nProcess\tBT\tWT\tTAT\n";

    for (int i = 0; i < n; i++) {
        cout << "P" << p[i] << "\t"
             << bt[i] << "\t"
             << wt[i] << "\t"
             << tat[i] << endl;

        totalWT += wt[i];
        totalTAT += tat[i];
    }

    cout << "\nAverage Waiting Time: " << totalWT / n;
    cout << "\nAverage Turnaround Time: " << totalTAT / n;

    return 0;
}
