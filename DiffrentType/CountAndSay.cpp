#include <iostream>
#include <string>
using namespace std;

class Solution {
public:
    string countAndSay(int n) {
        string current = "1";

        // Build each term from 2 up to n
        for (int step = 2; step <= n; ++step) {
            string nextTerm = "";
            int len = current.length();

            for (int i = 0; i < len; ) {
                char digit = current[i];
                int count = 0;

                // Count consecutive identical digits
                while (i < len && current[i] == digit) {
                    count++;
                    i++;
                }

                // Append count followed by the digit
                nextTerm += to_string(count) + digit;
            }

            current = nextTerm;
        }

        return current;
    }
};

// Entry point for local VS Code testing
int main() {
    Solution sol;

    int n = 4;
    cout << "n = " << n << " -> \"" << sol.countAndSay(n) << "\"" << endl; // Expected: "1211"

    return 0;
}
