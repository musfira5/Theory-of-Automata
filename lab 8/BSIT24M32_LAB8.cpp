
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

// Union of two regular expressions
string unite(string a, string b)
{
    if (a == "∅") return b;
    if (b == "∅") return a;
    if (a == b) return a;

    return "(" + a + "|" + b + ")";
}

// Concatenation of two regular expressions
string concat(string a, string b)
{
    if (a == "∅" || b == "∅")
        return "∅";

    if (a == "ε") return b;
    if (b == "ε") return a;

    return "(" + a + ")(" + b + ")";
}

// Kleene Star operation
string star(string a)
{
    if (a == "∅" || a == "ε")
        return "ε";

    return "(" + a + ")*";
}

int main()
{
    ifstream fin("Input.txt");

    if (!fin)
    {
        cout << "Error: Input.txt file not found!";
        return 1;
    }

    // Read input file line by line
    vector<vector<int>> data;
    string line;

    while (getline(fin, line))
    {
        // Remove comments
        size_t pos = line.find("/*");

        if (pos != string::npos)
            line = line.substr(0, pos);

        // Replace commas with spaces
        for (char &c : line)
        {
            if (c == ',')
                c = ' ';
        }

        stringstream ss(line);
        vector<int> row;
        int x;

        while (ss >> x)
            row.push_back(x);

        if (!row.empty())
            data.push_back(row);
    }

    fin.close();

    // Check input
    if (data.size() < 4)
    {
        cout << "Invalid input file!";
        return 1;
    }

    int n = data[0][0];       // Number of states
    int m = data[1][0];       // Number of characters
    int start = data[2][0];   // Starting state

    // Check transition data size
    if (n <= 0 || m <= 0 ||
        data.size() != n + 4 ||
        data[3].empty() ||
        data[3].size() > n ||
        start < 0 || start >= n)
    {
        cout << "Invalid DFA information!";
        return 1;
    }

    // Read final states
    vector<int> finals = data[3];

    for (int f : finals)
    {
        if (f < 0 || f >= n)
        {
            cout << "Invalid final state!";
            return 1;
        }
    }

    // Create 2D array for DFA transitions
    vector<vector<int>> transition(n, vector<int>(m));

    for (int i = 0; i < n; i++)
    {
        if (data[i + 4].size() != m + 1 ||
            data[i + 4][0] < 0 ||
            data[i + 4][0] >= n)
        {
            cout << "Invalid transition row!";
            return 1;
        }

        int state = data[i + 4][0];

        for (int j = 0; j < m; j++)
        {
            int destination = data[i + 4][j + 1];

            if (destination < 0 || destination >= n)
            {
                cout << "Invalid destination state!";
                return 1;
            }

            transition[state][j] = destination;
        }
    }

    // Add new start and final states
    int S = n;
    int F = n + 1;
    int total = n + 2;

    // 2D array to store regular expressions
    vector<vector<string>> R(
        total, vector<string>(total, "∅")
    );

    // Store DFA transitions as regular expressions
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            char symbol = 'a' + j;

            int destination = transition[i][j];

            string label(1, symbol);

            R[i][destination] =
                unite(R[i][destination], label);
        }
    }

    // Add epsilon transition from new start
    // to original start state
    R[S][start] = "ε";

    // Connect all original final states to new final
    for (int f : finals)
    {
        R[f][F] = unite(R[f][F], "ε");
    }

    cout << "\nOriginal DFA loaded successfully!\n";

    cout << "\nApplying State Elimination Method...\n";

    // Eliminate all original states
    for (int k = 0; k < n; k++)
    {
        cout << "\nEliminating q" << k << "...\n";

        string loop = star(R[k][k]);

        for (int i = 0; i < total; i++)
        {
            if (i == k || R[i][k] == "∅")
                continue;

            for (int j = 0; j < total; j++)
            {
                if (j == k || R[k][j] == "∅")
                    continue;

                // New path through eliminated state
                string newPath =
                    concat(
                        concat(R[i][k], loop),
                        R[k][j]
                    );

                // Update the regular expression
                R[i][j] = unite(R[i][j], newPath);
            }
        }

        // Remove eliminated state's connections
        for (int i = 0; i < total; i++)
        {
            R[i][k] = "∅";
            R[k][i] = "∅";
        }
    }

    // Display resultant regular expression
    cout << "\n====================================\n";
    cout << "     RESULTANT REGULAR EXPRESSION\n";
    cout << "====================================\n";

    cout << R[S][F] << endl;

    cout << "\n====================================\n";

    return 0;
}
