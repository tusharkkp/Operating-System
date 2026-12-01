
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

    for (int i = 0; i < n; i++)
    {
        int page = pages[i];

        // Check page hit
        if (find(memory.begin(), memory.end(), page) != memory.end())
        {
            cout << page << " -> Page Hit\n";
        }
        else
        {
            pageFaults++;

            // Demand paging
            if (memory.size() < frames)
            {
                memory.push_back(page);
            }
            else
            {
                int lru = 0;
                int leastRecent = n;

                // Find least recently used page
                for (int j = 0; j < memory.size(); j++)
                {
                    int k;

                    for (k = i - 1; k >= 0; k--)
                    {
                        if (pages[k] == memory[j])
                            break;
                    }

                    if (k < leastRecent)
                    {
                        leastRecent = k;
                        lru = j;
                    }
                }

                // Replace LRU page
                memory[lru] = page;
            }

            cout << page << " -> Page Fault\n";
        }

        // Display frames
        cout << "Memory: ";
        for (int x : memory)
            cout << x << " ";

        cout << endl;
    }

    cout << "\nTotal Page Faults: " << pageFaults << endl;
    cout << "Total Page Hits: " << n - pageFaults << endl;

    return 0;
}
