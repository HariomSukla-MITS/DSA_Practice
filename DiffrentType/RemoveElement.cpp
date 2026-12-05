#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    int removeElement(vector<int>& nums, int val) {
        // 'writeIndex' tracks the position for the next element not equal to val
        int writeIndex = 0;

        for (int readIndex = 0; readIndex < nums.size(); ++readIndex) {
            if (nums[readIndex] != val) {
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

    vector<int> nums = {0, 1, 2, 2, 3, 0, 4, 2};
    int val = 2;

    int k = sol.removeElement(nums, val);

    cout << "Remaining count (k): " << k << endl;
    cout << "Modified array: [";
    for (int i = 0; i < k; ++i) {
        cout << nums[i] << (i < k - 1 ? ", " : "");
    }
    cout << "]" << endl; // Expected: [0, 1, 3, 0, 4]

    return 0;
}
