#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        vector<vector<int>> result;
        vector<int> current;

        // Sort candidates to group duplicates together and enable early pruning
        sort(candidates.begin(), candidates.end());

        backtrack(candidates, target, 0, current, result);
        return result;
    }

private:
    void backtrack(const vector<int>& candidates, int remaining, int startIndex,
                   vector<int>& current, vector<vector<int>>& result) {
        // Base case: exact target reached
        if (remaining == 0) {
            result.push_back(current);
            return;
        }

        for (int i = startIndex; i < candidates.size(); ++i) {
            // Skip duplicate elements at the same decision level to avoid duplicate combinations
            if (i > startIndex && candidates[i] == candidates[i - 1]) continue;

            // Pruning: since array is sorted, no subsequent element can fit
            if (candidates[i] > remaining) break;

            current.push_back(candidates[i]);                                      // Choose
            backtrack(candidates, remaining - candidates[i], i + 1, current, result); // Move to i + 1 (use once)
            current.pop_back();                                                    // Un-choose (backtrack)
        }
    }
};

// Entry point for local VS Code testing
int main() {
    Solution sol;

    vector<int> candidates = {10, 1, 2, 7, 6, 1, 5};
    int target = 8;

    vector<vector<int>> combinations = sol.combinationSum2(candidates, target);

    cout << "Unique combinations summing to " << target << ":" << endl;
    for (const auto& combo : combinations) {
        cout << "[";
        for (int i = 0; i < combo.size(); ++i) {
            cout << combo[i] << (i < combo.size() - 1 ? ", " : "");
        }
        cout << "]" << endl;
    } // Expected:, [1, 2, 5], [1, 7], [2, 6]

    return 0;
}
