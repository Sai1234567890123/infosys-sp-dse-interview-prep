// LC 382 Linked List Random Node
#include <bits/stdc++.h>
using namespace std;
// Definition for singly-linked list (as on LeetCode).
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};
class Solution {
    ListNode* head;
    mt19937 rng{random_device{}()};
public:
    Solution(ListNode* head) : head(head) {}

    int getRandom() {
        // Reservoir sampling: keep the i-th node with probability 1/i.
        // Node i survives all later steps with prob (i/(i+1)) * ... * ((n-1)/n),
        // so every node ends up chosen with probability exactly 1/n, without knowing n in advance.
        int chosen = head->val, i = 1;
        for (ListNode* cur = head->next; cur; cur = cur->next) {
            i++;
            if (uniform_int_distribution<int>(1, i)(rng) == 1) chosen = cur->val;
        }
        return chosen;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    // example: values must come from the list; check frequencies are close to uniform
    ListNode* h = new ListNode(1, new ListNode(2, new ListNode(3)));
    Solution sol(h);
    map<int, int> freq; const int CALLS = 30000;
    for (int k = 0; k < CALLS; k++) freq[sol.getRandom()]++;
    for (auto& [v, c] : freq) if (v < 1 || v > 3) ok = false;
    for (int v = 1; v <= 3; v++) if (abs(freq[v] - CALLS / 3) > CALLS / 30) { ok = false; cout << "value " << v << " count " << freq[v] << "\n"; }
    {   // single node
        Solution s1(new ListNode(-5)); if (s1.getRandom() != -5) ok = false;
    }
    cout << (ok ? "OK 382" : "FAIL 382") << "\n";
}
