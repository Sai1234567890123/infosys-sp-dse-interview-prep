// LC 25 Reverse Nodes in k-Group
#include <bits/stdc++.h>
using namespace std;
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};
class Solution {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        ListNode dummy(0, head);
        ListNode* prevTail = &dummy;               // node just before the current group
        while (true) {
            ListNode* check = prevTail;
            for (int i = 0; i < k && check; i++) check = check->next;
            if (!check) break;                     // fewer than k nodes left: keep them as is
            ListNode* first = prevTail->next;      // becomes the tail after reversing
            ListNode* nextGroup = check->next;
            ListNode *prev = nextGroup, *cur = first;
            while (cur != nextGroup) {             // reverse k links, last one points to nextGroup
                ListNode* nx = cur->next;
                cur->next = prev;
                prev = cur; cur = nx;
            }
            prevTail->next = prev;                 // prev is the new head of the group
            prevTail = first;
        }
        return dummy.next;
    }
};
// ---- tests ----
ListNode* build(const vector<int>& v) { ListNode* h = nullptr; for (int i = (int)v.size() - 1; i >= 0; i--) h = new ListNode(v[i], h); return h; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
vector<int> brute(vector<int> v, int k) { for (size_t i = 0; i + k <= v.size(); i += k) reverse(v.begin() + i, v.begin() + i + k); return v; }
int main() {
    bool ok = true;
    if (toVec(Solution().reverseKGroup(build({1,2,3,4,5}), 2)) != vector<int>{2,1,4,3,5}) { ok = false; cout << "FAIL 25 ex1\n"; }
    if (toVec(Solution().reverseKGroup(build({1,2,3,4,5}), 3)) != vector<int>{3,2,1,4,5}) { ok = false; cout << "FAIL 25 ex2\n"; }
    mt19937 rng(10);
    for (int it = 0; it < 400 && ok; it++) {
        int n = rng() % 10 + 1, k = rng() % n + 1; vector<int> v(n); for (auto& x : v) x = rng() % 100;
        if (toVec(Solution().reverseKGroup(build(v), k)) != brute(v, k)) { ok = false; cout << "FAIL 25 brute\n"; }
    }
    if (ok) cout << "OK 25\n";
}
