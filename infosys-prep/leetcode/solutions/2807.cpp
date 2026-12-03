// LC 2807 Insert Greatest Common Divisors in Linked List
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
    ListNode* insertGreatestCommonDivisors(ListNode* head) {
        for (ListNode* cur = head; cur && cur->next; ) {
            ListNode* nxt = cur->next;
            cur->next = new ListNode(__gcd(cur->val, nxt->val), nxt);   // splice gcd node in between
            cur = nxt;                                                  // jump over the new node
        }
        return head;
    }
};
// ---- tests ----
ListNode* build(const vector<int>& v) { ListNode d; ListNode* t = &d; for (int x : v) { t->next = new ListNode(x); t = t->next; } return d.next; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool ok = true;
    ok &= toVec(Solution().insertGreatestCommonDivisors(build({18,6,10,3}))) == vector<int>({18,6,6,2,10,1,3});
    ok &= toVec(Solution().insertGreatestCommonDivisors(build({7}))) == vector<int>({7});
    if (!ok) { cout << "FAIL 2807 examples\n"; return 0; }
    mt19937 rng(67);
    for (int it = 0; it < 300; it++) {
        int n = 1 + rng() % 10; vector<int> v(n); for (auto& x : v) x = 1 + rng() % 60;
        vector<int> exp; for (int i = 0; i < n; i++) { if (i) exp.push_back(gcd(v[i-1], v[i])); exp.push_back(v[i]); }
        if (toVec(Solution().insertGreatestCommonDivisors(build(v))) != exp) { cout << "FAIL 2807 brute\n"; return 0; }
    }
    cout << "OK 2807\n";
}
