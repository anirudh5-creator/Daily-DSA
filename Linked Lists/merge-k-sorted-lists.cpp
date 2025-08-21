#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        vector<int> ans;
        for (int i = 0; i < lists.size(); i++) {
            ListNode* list = lists[i];
            while (list != NULL) {
                ans.push_back(list->val);
                list = list->next;
            }
        }
        sort(ans.begin(), ans.end());
        ListNode* final_ans = new ListNode(0);
        ListNode* dummy = final_ans;
        for (int i = 0; i < ans.size(); i++) {
            dummy->next = new ListNode(ans[i]);
            dummy = dummy->next;
        }
        return final_ans->next;
    }
};

void printList(ListNode* head) {
    while (head != NULL) {
        cout << head->val << " ";
        head = head->next;
    }
    cout << "NULL" << endl;
}

int main() {
    int k;
    cout << "Enter number of linked lists: ";
    cin >> k;

    vector<ListNode*> lists(k, nullptr);

    for (int i = 0; i < k; i++) {
        int size;
        cout << "Enter number of elements in list " << i + 1 << ": ";
        cin >> size;

        ListNode* head = nullptr;
        ListNode* tail = nullptr;

        cout << "Enter elements in sorted order: ";
        for (int j = 0; j < size; j++) {
            int value;
            cin >> value;
            ListNode* newNode = new ListNode(value);
            if (head == nullptr) {
                head = tail = newNode;
            } else {
                tail->next = newNode;
                tail = newNode;
            }
        }
        lists[i] = head;
    }

    Solution s;
    ListNode* merged = s.mergeKLists(lists);

    cout << "Merged Sorted Linked List: ";
    printList(merged);

    return 0;
}
