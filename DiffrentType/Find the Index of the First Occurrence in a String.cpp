#include <iostream>
#include <string>
using namespace std;

class Solution {
public:
    int strStr(string haystack, string needle) {
        int n = haystack.length();
        int m = needle.length();

        // Edge case: needle is longer than haystack
        if (m > n) return -1;

        // Check every possible starting index in haystack
        for (int i = 0; i <= n - m; ++i) {
            int j = 0;
            while (j < m && haystack[i + j] == needle[j]) {
                j++;
            }
            // All characters of needle matched
            if (j == m) {
                return i;
            }
        }

        return -1;
    }
};

// Entry point for local VS Code testing
int main() {
    Solution sol;

    string haystack = "sadbutsad";
    string needle = "sad";

    cout << "First occurrence index: " << sol.strStr(haystack, needle) << endl; // Expected: 0

    return 0;
}
