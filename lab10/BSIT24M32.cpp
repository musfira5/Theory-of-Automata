
#include <iostream>
#include <cstring>
#include <string>
using namespace std;

// Recursive function to simulate PDA
bool PDA(char input[], int index, int state, string &stack)
{
    // Check if input is completely processed
    if (input[index] == '\0')
    {
        // Epsilon transition from q1 to qf
        if (state == 1 && stack == "z")
        {
            return true;
        }

        return false;
    }

    char current = input[index];

    // State q0: Reading a's
    if (state == 0)
    {
        if (current == 'a')
        {
            // Push a onto stack
            stack.push_back('a');

            return PDA(input, index + 1, 0, stack);
        }
        else if (current == 'b' && stack.back() == 'a')
        {
            // First b: Pop a and move to q1
            stack.pop_back();

            return PDA(input, index + 1, 1, stack);
        }
        else
        {
            return false;
        }
    }

    // State q1: Reading b's
    else if (state == 1)
    {
        if (current == 'b' && stack.back() == 'a')
        {
            // Pop one a for each b
            stack.pop_back();

            return PDA(input, index + 1, 1, stack);
        }
        else
        {
            return false;
        }
    }

    return false;
}

int main()
{
    char input[100];

    cout << "Enter a string: ";
    cin.getline(input, 100);

    // Initialize stack with bottom symbol z
    string stack = "z";

    // Start from state q0
    if (PDA(input, 0, 0, stack))
    {
        cout << "String Accepted!";
    }
    else
    {
        cout << "String Rejected!";
    }

    return 0;
}
