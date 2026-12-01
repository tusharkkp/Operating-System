
#include <iostream>
using namespace std;

int main()
{
    int available = 3;

    int allocation[] = {1, 2, 1};
    int maximum[] = {3, 3, 2};
    int n = 3;

    int need[3];

    for(int i = 0; i < n; i++)
        need[i] = maximum[i] - allocation[i];

    cout << "Initial Available Resources: " << available << endl;

    // Case A: Increase Available
    int add;
    cout << "\nEnter resources to add: ";
    cin >> add;

    available += add;

    cout << "Available after addition: " << available << endl;

    // Case B: Decrease Available
    int remove;
    cout << "\nEnter resources to remove: ";
    cin >> remove;

    if(remove > available)
    {
        cout << "Cannot remove resources!" << endl;
        return 0;
    }

    int newAvailable = available - remove;

    // Check safety
    bool safe = true;

    for(int i = 0; i < n; i++)
    {
        if(need[i] > newAvailable + allocation[i])
        {
            safe = false;
            break;
        }
    }

    if(safe)
    {
        available = newAvailable;
        cout << "Resources removed safely." << endl;
    }
    else
    {
        cout << "Removal may cause unsafe state!" << endl;
    }

    cout << "Final Available Resources: " << available << endl;

    return 0;
}
