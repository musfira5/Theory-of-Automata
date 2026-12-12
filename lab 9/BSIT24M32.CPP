
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
using namespace std;

int main()
{
    ifstream file("Input.txt");

    if (!file)
    {
        cout << "Error: Input.txt file not found!" << endl;
        return 0;
    }

    int n, m, start;

    // Read input file and remove comments
    vector<int> data;
    string line;

    while (getline(file, line))
    {
        size_t pos = line.find("/*");

        if (pos != string::npos)
            line = line.substr(0, pos);

        replace(line.begin(), line.end(), ',', ' ');

        stringstream ss(line);
        int x;

        while (ss >> x)
            data.push_back(x);
    }

    file.close();

    int index = 0;

    n = data[index++];       // Number of states
    m = data[index++];       // Number of characters
    start = data[index++];   // Starting state

    // Read final states
    int f;
    vector<int> finalStates;

    string dummy;

    // Number of final states is not separately given.
    // Read the final-state line directly from the file format.
    // We therefore parse the file again for its individual lines.

    ifstream input("Input.txt");
    vector<vector<int>> rows;

    while (getline(input, line))
    {
        size_t pos = line.find("/*");

        if (pos != string::npos)
            line = line.substr(0, pos);

        replace(line.begin(), line.end(), ',', ' ');

        stringstream ss(line);
        vector<int> row;

        int x;
        while (ss >> x)
            row.push_back(x);

        if (!row.empty())
            rows.push_back(row);
    }

    input.close();

    finalStates = rows[3];

    // Read transition table in 2D array
    int transition[100][100];

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            transition[i][j] = rows[4 + i][j + 1];
        }
    }

    // Mark final and non-final states
    vector<int> group(n, 0);

    for (int i = 0; i < n; i++)
    {
        if (find(finalStates.begin(), finalStates.end(), i)
            != finalStates.end())
        {
            group[i] = 1;
        }
    }

    // DFA Minimization using Partition Refinement
    while (true)
    {
        map<vector<int>, int> groups;
        vector<int> newGroup(n);

        int groupCount = 0;

        for (int i = 0; i < n; i++)
        {
            vector<int> signature;

            // Current partition
            signature.push_back(group[i]);

            // Partitions of destination states
            for (int j = 0; j < m; j++)
            {
                signature.push_back(group[transition[i][j]]);
            }

            if (groups.find(signature) == groups.end())
            {
                groups[signature] = groupCount++;
            }

            newGroup[i] = groups[signature];
        }

        if (newGroup == group)
            break;

        group = newGroup;
    }

    // Count minimized states
    int totalGroups = *max_element(group.begin(), group.end()) + 1;

    // Display minimized DFA
    cout << "\n========== MINIMIZED DFA ==========\n";

    cout << "\nTotal Minimized States: "
         << totalGroups << endl;

    cout << "Starting State: M" << group[start] << endl;

    cout << "Final States: ";

    for (int g = 0; g < totalGroups; g++)
    {
        bool isFinal = false;

        for (int i = 0; i < n; i++)
        {
            if (group[i] == g &&
                find(finalStates.begin(), finalStates.end(), i)
                != finalStates.end())
            {
                isFinal = true;
                break;
            }
        }

        if (isFinal)
            cout << "M" << g << " ";
    }

    cout << "\n\nEquivalent States:\n";

    for (int g = 0; g < totalGroups; g++)
    {
        cout << "M" << g << " = { ";

        for (int i = 0; i < n; i++)
        {
            if (group[i] == g)
                cout << "q" << i << " ";
        }

        cout << "}\n";
    }

    cout << "\nMinimized Transition Table:\n";

    cout << "State\t a\t b\n";

    for (int g = 0; g < totalGroups; g++)
    {
        int representative = -1;

        for (int i = 0; i < n; i++)
        {
            if (group[i] == g)
            {
                representative = i;
                break;
            }
        }

        cout << "M" << g << "\t";

        for (int j = 0; j < m; j++)
        {
            cout << "M" << group[transition[representative][j]]
                 << "\t";
        }

        cout << endl;
    }

    cout << "\n===================================\n";

    return 0;
}
