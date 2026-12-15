#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        vector<vector<int>> result;
        vector<int> current;

        // Sort candidates to enable early pruning when candidate > remaining target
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
            // Since candidates is sorted, no subsequent elements can fit
            if (candidates[i] > remaining) break;

            current.push_back(candidates[i]);                                  // Choose
            backtrack(candidates, remaining - candidates[i], i, current, result); // Reuse same index 'i'
            current.pop_back();                                                // Un-choose (backtrack)
        }
    }
};

// Entry point for local VS Code testing
int main() {
    Solution sol;

    vector<int> candidates = {2, 3, 6, 7};
    int target = 7;

    vector<vector<int>> combinations = sol.combinationSum(candidates, target);

    cout << "Combinations summing to " << target << ":" << endl;
    for (const auto& combo : combinations) {
        cout << "[";
        for (int i = 0; i < combo.size(); ++i) {
            cout << combo[i] << (i < combo.size() - 1 ? ", " : "");
        }
        cout << "]" << endl;
    } // Expected: [2, 2, 3] and [7]

    return 0;
}
