#include <iostream>
using namespace std;

// Definition for singly-linked list
struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        // Dummy node handles swapping the very first pair cleanly
        ListNode dummy(0, head);
        ListNode* prev = &dummy;

        // Ensure there are at least two nodes left to swap
        while (prev->next != nullptr && prev->next->next != nullptr) {
            ListNode* first = prev->next;
            ListNode* second = prev->next->next;

            // Rewire pointers to swap first and second
            first->next = second->next;
            second->next = first;
            prev->next = second;

            // Advance prev to the end of the swapped pair
            prev = first;
        }

        return dummy.next;
    }
};

// Helper function to print the linked list
void printList(ListNode* head) {
    while (head != nullptr) {
        cout << head->val;
        if (head->next != nullptr) cout << " -> ";
        head = head->next;
    }
    cout << endl;
}

// Entry point for local VS Code testing
int main() {
    // Example: 1 -> 2 -> 3 -> 4  =>  2 -> 1 -> 4 -> 3
    ListNode* head = new ListNode(1, new ListNode(2, new ListNode(3, new ListNode(4))));

    Solution sol;
    ListNode* swapped = sol.swapPairs(head);

    cout << "Swapped List: ";
    printList(swapped);

    return 0;
}
