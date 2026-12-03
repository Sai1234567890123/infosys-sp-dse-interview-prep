// LC 2816 Double a Number Represented as a Linked List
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
    ListNode* doubleIt(ListNode* head) {
        // a digit d doubled sends a carry of 1 to the left exactly when d >= 5,
        // so each node only needs to look at the next node: one forward pass, no reversing
        if (head->val >= 5) head = new ListNode(0, head);   // room for the leading carry
        for (ListNode* cur = head; cur; cur = cur->next) {
            int carryIn = (cur->next && cur->next->val >= 5) ? 1 : 0;
            cur->val = (cur->val * 2) % 10 + carryIn;            // never exceeds 9
        }
        return head;
    }
};
// ---- tests ----
ListNode* build(const vector<int>& v) { ListNode* h = nullptr; for (int i = (int)v.size() - 1; i >= 0; i--) h = new ListNode(v[i], h); return h; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
vector<int> bruteDouble(vector<int> a) {
    reverse(a.begin(), a.end()); vector<int> r; int c = 0;
    for (size_t i = 0; i < a.size() || c; i++) { int s = c + (i < a.size() ? 2 * a[i] : 0); r.push_back(s % 10); c = s / 10; }
    reverse(r.begin(), r.end()); return r;
}
int main() {
    bool ok = true;
    ok &= toVec(Solution().doubleIt(build({1,8,9}))) == vector<int>({3,7,8});
    ok &= toVec(Solution().doubleIt(build({9,9,9}))) == vector<int>({1,9,9,8});
    ok &= toVec(Solution().doubleIt(build({0}))) == vector<int>({0});
    mt19937 rng(83);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> v(n); for (auto& x : v) x = rng() % 10; if (n > 1 && v[0] == 0) v[0] = 1 + rng() % 9;
        if (toVec(Solution().doubleIt(build(v))) != bruteDouble(v)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2816" : "FAIL 2816") << "\n";
}
