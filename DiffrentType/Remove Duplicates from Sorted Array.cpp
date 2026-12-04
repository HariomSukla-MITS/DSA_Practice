#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        if (nums.empty()) return 0;

        // 'writeIndex' tracks the position for the next unique element
        int writeIndex = 1;

        for (int readIndex = 1; readIndex < nums.size(); ++readIndex) {
            // Since the array is sorted, a new unique value differs from the previous one
            if (nums[readIndex] != nums[readIndex - 1]) {
                nums[writeIndex] = nums[readIndex];
                writeIndex++;
            }
        }

        return writeIndex;
    }
};

// Entry point for local VS Code testing
int main() {
    Solution sol;

    vector<int> nums = {0, 0, 1, 1, 1, 2, 2, 3, 3, 4};
    int k = sol.removeDuplicates(nums);

    cout << "Unique count (k): " << k << endl;
    cout << "Modified array: [";
    for (int i = 0; i < k; ++i) {
        cout << nums[i] << (i < k - 1 ? ", " : "");
    }
    cout << "]" << endl; // Expected: [0, 1, 2, 3, 4]

    return 0;
}
