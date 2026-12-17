#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        int n = nums.size();

        // Step 1: Place each number x in the range [1, n] at its target index (x - 1)
        for (int i = 0; i < n; ++i) {
            while (nums[i] >= 1 && nums[i] <= n && nums[nums[i] - 1] != nums[i]) {
                swap(nums[i], nums[nums[i] - 1]);
            }
        }

        // Step 2: The first index i where nums[i] != i + 1 gives the smallest missing positive
        for (int i = 0; i < n; ++i) {
            if (nums[i] != i + 1) {
                return i + 1;
            }
        }

        // If all numbers from 1 to n are present, the answer is n + 1
        return n + 1;
    }
};

// Entry point for local VS Code testing
int main() {
    Solution sol;

    vector<int> nums1 = {3, 4, -1, 1};
    vector<int> nums2 = {1, 2, 0};

    cout << "First missing positive in [3, 4, -1, 1]: " << sol.firstMissingPositive(nums1) << endl; // Expected: 2
    cout << "First missing positive in: " << sol.firstMissingPositive(nums2) << endl;    // Expected: 3

    return 0;
}
