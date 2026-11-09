
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
using namespace std;


int main()
{
    // Open the input file
    ifstream fin("Input.txt");

    if (!fin)
    {
        cout << "Error: Input.txt file not found!";
        return 1;
    }

    // Read basic DFA information
    int N, M, startState;

    fin >> N;
    fin >> M;
    fin >> startState;

    // Ignore remaining newline
    fin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Array of all states
    int* states = new int[N];

    for (int i = 0; i < N; i++)
        states[i] = i;

    // Array of input characters
    char* alphabet = new char[M];

    for (int i = 0; i < M; i++)
        alphabet[i] = 'a' + i;

    // Read final states from file
    string line;
    getline(fin, line);

    stringstream ss(line);

    int temp;
    int F = 0;

    // Count final states
    while (ss >> temp)
    {
        F++;

        if (ss.peek() == ',')
            ss.ignore();
    }

    // Allocate final states array
    int* finalStates = new int[F];

    // Read final states again
    ss.clear();
    ss.str(line);

    for (int i = 0; i < F; i++)
    {
        ss >> finalStates[i];

        if (ss.peek() == ',')
            ss.ignore();
    }

    // Allocate 2-D transition matrix on heap
    int** transition = new int*[N];

    for (int i = 0; i < N; i++)
        transition[i] = new int[M];

    // Read transition table from file
    for (int i = 0; i < N; i++)
    {
        getline(fin, line);

        stringstream row(line);

        int stateNumber;
        char comma;

        row >> stateNumber;
        row >> comma;

        for (int j = 0; j < M; j++)
        {
            row >> transition[stateNumber][j];

            if (j < M - 1)
                row >> comma;
        }
    }

    // Close input file
    fin.close();

    // Input string
    char input[100];
    char inputChar;

    // DFA variables
    int currentState = startState;
    int col;
    int safeCol;

    bool valid = true;
    bool accepted = false;

    cout << "Enter String: ";
    cin.width(100);
    cin >> input;

    // Iterative extended transition function
    for (int i = 0; input[i] != '\0'; i++)
    {
        inputChar = input[i];
        col = -1;

        // Find column of input character
        for (int j = 0; j < M; j++)
        {
            col = (alphabet[j] == inputChar) ? j : col;
        }

        // Check whether input character is valid
        valid = valid && (col >= 0);

        safeCol = (col >= 0) ? col : 0;

        // Apply transition function
        currentState = (valid) ?
            transition[currentState][safeCol] :
            currentState;
    }

    // Check whether current state is final
    for (int i = 0; i < F; i++)
    {
        accepted = accepted ||
                   (currentState == finalStates[i]);
    }

    // Display result
    cout << (valid ?
        (accepted ? "Success: String Accepted"
                  : "Failure: String Rejected")
        : "Invalid Input");

    cout << endl;

    // Free allocated memory
    for (int i = 0; i < N; i++)
        delete[] transition[i];

    delete[] transition;
    delete[] states;
    delete[] alphabet;
    delete[] finalStates;

    return 0;
}
