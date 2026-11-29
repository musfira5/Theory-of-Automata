
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <queue>
#include <map>
#include <algorithm>
#include <string>
#include <limits>

using namespace std;

// Function to read comma-separated numbers
vector<int> getNumbers(string str)
{
    vector<int> numbers;

    if (str.empty())
        return numbers;

    stringstream ss(str);
    string value;

    while (getline(ss, value, ','))
    {
        if (!value.empty())
            numbers.push_back(stoi(value));
    }

    return numbers;
}

int main()
{
    ifstream fin("Input.txt");

    if (!fin)
    {
        cout << "Input.txt file not found!";
        return 1;
    }

    int n, m, start;

    // Read basic NFA information
    fin >> n >> m >> start;

    fin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Read final states
    string line;
    getline(fin, line);

    vector<int> finalStates = getNumbers(line);

    // =====================================
    // STEP 1: CREATE DYNAMIC 3D ARRAY
    // =====================================

    int ***transition = new int**[n];

    for (int i = 0; i < n; i++)
    {
        transition[i] = new int*[m];

        for (int j = 0; j < m; j++)
        {
            transition[i][j] = new int[n];

            for (int k = 0; k < n; k++)
            {
                transition[i][j][k] = 0;
            }
        }
    }

    // =====================================
    // STEP 2: READ NFA TRANSITION TABLE
    // =====================================

    for (int i = 0; i < n; i++)
    {
        getline(fin, line);

        if (line.empty())
        {
            i--;
            continue;
        }

        stringstream ss(line);
        string part;

        vector<string> parts;

        // Split line using colon :
        while (getline(ss, part, ':'))
        {
            parts.push_back(part);
        }

        int state = stoi(parts[0]);

        // Read destinations for each character
        for (int j = 0; j < m; j++)
        {
            vector<int> destinations = getNumbers(parts[j + 1]);

            for (int k : destinations)
            {
                transition[state][j][k] = 1;
            }
        }
    }

    fin.close();

    // =====================================
    // STEP 3: SUBSET CONSTRUCTION METHOD
    // =====================================

    vector<vector<int>> dfaStates;

    vector<vector<int>> dfaTransition;

    map<vector<int>, int> stateID;

    queue<int> q;

    // Initial DFA state contains NFA start state
    vector<int> initialState = {start};

    dfaStates.push_back(initialState);

    stateID[initialState] = 0;

    q.push(0);

    // Process all DFA states
    while (!q.empty())
    {
        int currentID = q.front();
        q.pop();

        vector<int> currentSet = dfaStates[currentID];

        vector<int> row;

        // Process every input character
        for (int symbol = 0; symbol < m; symbol++)
        {
            vector<int> nextSet;

            // Check all states in current subset
            for (int state : currentSet)
            {
                // Check all possible destinations
                for (int dest = 0; dest < n; dest++)
                {
                    if (transition[state][symbol][dest] == 1)
                    {
                        nextSet.push_back(dest);
                    }
                }
            }

            // Remove duplicate states
            sort(nextSet.begin(), nextSet.end());

            nextSet.erase(
                unique(nextSet.begin(), nextSet.end()),
                nextSet.end()
            );

            // Check whether this subset already exists
            if (stateID.find(nextSet) == stateID.end())
            {
                int newID = dfaStates.size();

                stateID[nextSet] = newID;

                dfaStates.push_back(nextSet);

                q.push(newID);
            }

            // Store DFA transition
            row.push_back(stateID[nextSet]);
        }

        dfaTransition.push_back(row);
    }

    // =====================================
    // STEP 4: DISPLAY RESULTANT DFA
    // =====================================

    cout << "\n========== RESULTANT DFA ==========\n";

    cout << "\nTotal DFA States: " << dfaStates.size();

    cout << "\n\nDFA State Details:\n";

    for (int i = 0; i < dfaStates.size(); i++)
    {
        cout << "D" << i << " = {";

        for (int j = 0; j < dfaStates[i].size(); j++)
        {
            cout << dfaStates[i][j];

            if (j != dfaStates[i].size() - 1)
                cout << ",";
        }

        cout << "}";

        if (find(dfaStates[i].begin(),
                 dfaStates[i].end(),
                 start) != dfaStates[i].end()
                 && i == 0)
        {
            cout << " (Initial)";
        }

        // Check whether DFA state is final
        bool isFinal = false;

        for (int state : dfaStates[i])
        {
            if (find(finalStates.begin(),
                     finalStates.end(),
                     state) != finalStates.end())
            {
                isFinal = true;
                break;
            }
        }

        if (isFinal)
            cout << " (Final)";

        cout << endl;
    }

    cout << "\nDFA TRANSITION TABLE\n";

    cout << "State\t";

    for (int j = 0; j < m; j++)
        cout << j << "\t";

    cout << endl;

    for (int i = 0; i < dfaStates.size(); i++)
    {
        cout << "D" << i << "\t";

        for (int j = 0; j < m; j++)
        {
            cout << "D" << dfaTransition[i][j] << "\t";
        }

        cout << endl;
    }

    // =====================================
    // STEP 5: FREE DYNAMIC MEMORY
    // =====================================

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            delete[] transition[i][j];
        }

        delete[] transition[i];
    }

    delete[] transition;

    return 0;
}
