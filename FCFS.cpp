
#include <iostream>
using namespace std;

int main() {
    int n;
    int bt[20], wt[20], tat[20];

    cout << "Enter number of processes: ";
    cin >> n;

    // Input burst time
    for (int i = 0; i < n; i++) {
        cout << "Enter Burst Time for P" << i + 1 << ": ";
        cin >> bt[i];
    }

    // Calculate Waiting Time
    wt[0] = 0;

    for (int i = 1; i < n; i++) {
        wt[i] = wt[i - 1] + bt[i - 1];
    }

    // Calculate Turnaround Time
    for (int i = 0; i < n; i++) {
        tat[i] = wt[i] + bt[i];
    }

    // Display results
    float totalWT = 0, totalTAT = 0;

    cout << "\nProcess\tBT\tWT\tTAT\n";

    for (int i = 0; i < n; i++) {
        cout << "P" << i + 1 << "\t"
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
