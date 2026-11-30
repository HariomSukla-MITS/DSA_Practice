#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Solution {
public:
    vector<string> generateParenthesis(int n) {
        vector<string> result;
        string current;
        backtrack(n, 0, 0, current, result);
        return result;
    }

private:
    void backtrack(int n, int openCount, int closeCount, string& current, vector<string>& result) {
        // Base case: string has reached full length of 2 * n
        if (current.length() == 2 * n) {
            result.push_back(current);
            return;
        }

        // Rule 1: We can add '(' if we haven't used all n opening parentheses
        if (openCount < n) {
            current.push_back('(');
            backtrack(n, openCount + 1, closeCount, current, result);
            current.pop_back(); // Backtrack
        }

        // Rule 2: We can add ')' only if it won't exceed the number of '(' placed so far
        if (closeCount < openCount) {
            current.push_back(')');
            backtrack(n, openCount, closeCount + 1, current, result);
            current.pop_back(); // Backtrack
        }
    }
};

// Entry point for local VS Code testing
int main() {
    Solution sol;

    int n = 3;
    vector<string> combinations = sol.generateParenthesis(n);

    cout << "Valid Parentheses for n = " << n << ":" << endl;
    for (const string& s : combinations) {
        cout << "\"" << s << "\" ";
    }
    cout << endl; // Expected: "((()))" "(()())" "(())()" "()(())" "()()()"

    return 0;
}
