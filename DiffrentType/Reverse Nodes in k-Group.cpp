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
    ListNode* reverseKGroup(ListNode* head, int k) {
        if (!head || k == 1) return head;

        ListNode dummy(0, head);
        ListNode* groupPrev = &dummy;

        while (true) {
            // Find the k-th node from groupPrev
            ListNode* kth = getKthNode(groupPrev, k);
            if (!kth) break; // Fewer than k nodes remaining; leave as-is

            ListNode* groupNext = kth->next;

            // Reverse the k nodes in the current group
            ListNode* prev = groupNext;
            ListNode* curr = groupPrev->next;

            while (curr != groupNext) {
                ListNode* temp = curr->next;
                curr->next = prev;
                prev = curr;
                curr = temp;
            }

            // Connect the previous group to the newly reversed group
            ListNode* oldGroupStart = groupPrev->next;
            groupPrev->next = kth;
            groupPrev = oldGroupStart;
        }

        return dummy.next;
    }

private:
    // Helper to walk k steps forward; returns nullptr if fewer than k nodes remain
    ListNode* getKthNode(ListNode* curr, int k) {
        while (curr && k > 0) {
            curr = curr->next;
            k--;
        }
        return curr;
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
    // Example: 1 -> 2 -> 3 -> 4 -> 5, k = 2  =>  2 -> 1 -> 4 -> 3 -> 5
    ListNode* head = new ListNode(1, new ListNode(2, new ListNode(3, new ListNode(4, new ListNode(5)))));
    int k = 2;

    Solution sol;
    ListNode* result = sol.reverseKGroup(head, k);

    cout << "Reversed in groups of " << k << ": ";
    printList(result);

    return 0;
}
