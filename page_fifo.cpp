
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
    int n, frames;

    cout << "Enter number of pages: ";
    cin >> n;

    int pages[n];

    cout << "Enter page reference string: ";
    for (int i = 0; i < n; i++)
        cin >> pages[i];

    cout << "Enter number of frames: ";
    cin >> frames;

    vector<int> memory;

    int pageFaults = 0;

    cout << "\nPage Replacement using FIFO\n";

    for (int i = 0; i < n; i++)
    {
        int page = pages[i];

        // Check if page is already in memory
        if (find(memory.begin(), memory.end(), page) != memory.end())
        {
            cout << page << " -> Page Hit\n";
        }
        else
        {
            pageFaults++;

            // Demand paging: Load page when required
            if (memory.size() < frames)
            {
                memory.push_back(page);
            }
            else
            {
                // FIFO: Remove the oldest page
                memory.erase(memory.begin());
                memory.push_back(page);
            }

            cout << page << " -> Page Fault\n";
        }

        // Display current memory frames
        cout << "Memory: ";
        for (int x : memory)
            cout << x << " ";

        cout << endl;
    }

    cout << "\nTotal Page Faults: " << pageFaults << endl;
    cout << "Total Page Hits: " << n - pageFaults << endl;

    return 0;
}
