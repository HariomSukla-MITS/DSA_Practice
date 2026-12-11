#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    int searchInsert(vector<int>& nums, int target) {
        int left = 0;
        int right = nums.size() - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (nums[mid] == target) {
                return mid; // Target found
            } else if (nums[mid] < target) {
                left = mid + 1;  // Search right half
            } else {
                right = mid - 1; // Search left half
            }
        }

        // When target is not found, 'left' points to the exact insertion index
        return left;
    }
};

// Entry point for local VS Code testing
int main() {
    Solution sol;

    vector<int> nums = {1, 3, 5, 6};

    cout << "Target 5 -> Index: " << sol.searchInsert(nums, 5) << endl; // Expected: 2
    cout << "Target 2 -> Index: " << sol.searchInsert(nums, 2) << endl; // Expected: 1
    cout << "Target 7 -> Index: " << sol.searchInsert(nums, 7) << endl; // Expected: 4

    return 0;
}
