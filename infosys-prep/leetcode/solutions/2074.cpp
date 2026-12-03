// LC 2074 Reverse Nodes in Even Length Groups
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
    ListNode* reverseEvenLengthGroups(ListNode* head) {
        ListNode* prev = head;                  // last node of the previous group (group 1 is never reversed)
        for (int want = 2; prev->next; want++) {
            // measure the actual length of this group (the last group may be short)
            int len = 0;
            ListNode* p = prev->next;
            while (p && len < want) { p = p->next; len++; }
            ListNode* first = prev->next;       // first node of this group
            if (len % 2 == 0) {
                // reverse len nodes after prev; p is the node after the group
                ListNode* cur = first; ListNode* rev = p;
                for (int i = 0; i < len; i++) {
                    ListNode* nx = cur->next;
                    cur->next = rev;
                    rev = cur;
                    cur = nx;
                }
                prev->next = rev;               // new group head
                prev = first;                   // old first node is now the group's tail
            } else {
                for (int i = 0; i < len; i++) prev = prev->next;   // just skip the group
            }
        }
        return head;
    }
};
// ---- tests ----
ListNode* build(const vector<int>& v) { ListNode d, *t = &d; for (int x : v) t = t->next = new ListNode(x); return d.next; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool ok = true;
    vector<vector<int>> in = {{5,2,6,3,9,1,7,3,8,4},{1,1,0,6},{1,1,0,6,5}}, out = {{5,6,2,3,9,1,4,8,3,7},{1,0,1,6},{1,0,1,5,6}};
    for (int i = 0; i < 3; i++) if (toVec(Solution().reverseEvenLengthGroups(build(in[i]))) != out[i]) { ok = false; cout << "FAIL 2074 ex" << i + 1 << "\n"; }
    mt19937 rng(2074);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 25 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 50;
        vector<int> e = v; for (int s = 0, g = 1; s < n; s += g, g++) { int len = min(g, n - s); if (len % 2 == 0) reverse(e.begin() + s, e.begin() + s + len); }
        if (toVec(Solution().reverseEvenLengthGroups(build(v))) != e) { ok = false; cout << "FAIL 2074 brute\n"; }
    }
    if (ok) cout << "OK 2074\n";
}
