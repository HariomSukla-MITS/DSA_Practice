#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        int first = findBound(nums, target, true);
        // If target isn't in the array, no need to search for the ending position
        if (first == -1) return {-1, -1};

        int last = findBound(nums, target, false);
        return {first, last};
    }

private:
    int findBound(const vector<int>& nums, int target, bool isFirst) {
        int left = 0;
        int right = nums.size() - 1;
        int bound = -1;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (nums[mid] == target) {
                bound = mid; // Record potential answer
                if (isFirst) {
                    right = mid - 1; // Keep searching left for an earlier occurrence
                } else {
                    left = mid + 1;  // Keep searching right for a later occurrence
                }
            } else if (nums[mid] < target) {
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        return bound;
    }
};

// Entry point for local VS Code testing
int main() {
    Solution sol;

    vector<int> nums = {5, 7, 7, 8, 8, 10};
    int target = 8;

    vector<int> range = sol.searchRange(nums, target);
    cout << "Range for " << target << ": [" << range[0] << ", " << range[1] << "]" << endl; // Expected: [3, 4]

    return 0;
}
