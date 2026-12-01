
#include <iostream>
#include <vector>
#include <map>
#include <string>
using namespace std;

struct Inode
{
    int id;
    string name;
    string data;
};

map<string, Inode> files;
vector<int> FAT(10, -1);

int inodeCount = 1;

// Create file
void createFile(string name)
{
    if (files.find(name) != files.end())
    {
        cout << "File already exists!\n";
        return;
    }

    Inode node;
    node.id = inodeCount++;
    node.name = name;
    node.data = "";

    files[name] = node;

    cout << "File created successfully!\n";
}

// Write to file
void writeFile(string name)
{
    if (files.find(name) == files.end())
    {
        cout << "File not found!\n";
        return;
    }

    string data;
    cout << "Enter data: ";
    cin.ignore();
    getline(cin, data);

    files[name].data = data;

    // Allocate a free block
    for (int i = 0; i < FAT.size(); i++)
    {
        if (FAT[i] == -1)
        {
            FAT[i] = files[name].id;
            cout << "Data written successfully!\n";
            cout << "Block allocated: " << i << endl;
            return;
        }
    }

    cout << "Disk is full!\n";
}

// Read file
void readFile(string name)
{
    if (files.find(name) == files.end())
    {
        cout << "File not found!\n";
        return;
    }

    cout << "File Content: " << files[name].data << endl;
}

// Delete file
void deleteFile(string name)
{
    if (files.find(name) == files.end())
    {
        cout << "File not found!\n";
        return;
    }

    int id = files[name].id;

    // Free allocated blocks
    for (int i = 0; i < FAT.size(); i++)
    {
        if (FAT[i] == id)
            FAT[i] = -1;
    }

    files.erase(name);

    cout << "File deleted successfully!\n";
}

// Display files
void displayFiles()
{
    cout << "\nFiles in File System:\n";

    for (auto f : files)
        cout << f.first << " (Inode ID: "
             << f.second.id << ")\n";
}

int main()
{
    int choice;
    string name;

    while (true)
    {
        cout << "\n\n--- SIMPLE FILE SYSTEM ---\n";
        cout << "1. Create File\n";
        cout << "2. Write File\n";
        cout << "3. Read File\n";
        cout << "4. Delete File\n";
        cout << "5. Display Files\n";
        cout << "6. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 6)
            break;

        switch (choice)
        {
            case 1:
                cout << "Enter filename: ";
                cin >> name;
                createFile(name);
                break;

            case 2:
                cout << "Enter filename: ";
                cin >> name;
                writeFile(name);
                break;

            case 3:
                cout << "Enter filename: ";
                cin >> name;
                readFile(name);
                break;

            case 4:
                cout << "Enter filename: ";
                cin >> name;
                deleteFile(name);
                break;

            case 5:
                displayFiles();
                break;

            default:
                cout << "Invalid choice!\n";
        }
    }

    return 0;
}
