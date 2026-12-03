// LC 142 Linked List Cycle II
#include <bits/stdc++.h>
using namespace std;
struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(NULL) {}
};
class Solution {
public:
    ListNode *detectCycle(ListNode *head) {
        ListNode *slow = head, *fast = head;
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) {                 // they met inside the cycle
                ListNode* p = head;
                while (p != slow) { p = p->next; slow = slow->next; }   // equal steps reach the entry
                return p;
            }
        }
        return nullptr;                         // fast fell off the end: no cycle
    }
};
// ---- tests ----
vector<ListNode*> build(const vector<int>& v, int pos) {
    vector<ListNode*> nodes; for (int x : v) nodes.push_back(new ListNode(x));
    for (size_t i = 0; i + 1 < nodes.size(); i++) nodes[i]->next = nodes[i + 1];
    if (pos >= 0 && !nodes.empty()) nodes.back()->next = nodes[pos];
    return nodes;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>, int>> tc = {{vector<int>{3,2,0,-4},1},{vector<int>{1,2},0},{vector<int>{1},-1},{vector<int>{},-1}};
    for (auto& [v, pos] : tc) {
        auto nodes = build(v, pos);
        ListNode* got = Solution().detectCycle(nodes.empty() ? nullptr : nodes[0]);
        ListNode* exp = pos >= 0 ? nodes[pos] : nullptr;
        if (got != exp) { ok = false; cout << "FAIL 142\n"; }
    }
    mt19937 rng(15);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 10 + 1, pos = (int)(rng() % (n + 1)) - 1;
        vector<int> v(n); auto nodes = build(v, pos);
        if (Solution().detectCycle(nodes[0]) != (pos >= 0 ? nodes[pos] : nullptr)) { ok = false; cout << "FAIL 142 rand\n"; break; }
    }
    if (ok) cout << "OK 142\n";
}
