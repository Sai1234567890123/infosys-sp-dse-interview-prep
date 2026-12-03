// LC 445 Add Two Numbers II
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
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        stack<int> s1, s2;                         // stacks give digits from least significant end
        for (; l1; l1 = l1->next) s1.push(l1->val);
        for (; l2; l2 = l2->next) s2.push(l2->val);
        ListNode* head = nullptr;
        int carry = 0;
        while (!s1.empty() || !s2.empty() || carry) {
            int sum = carry;
            if (!s1.empty()) { sum += s1.top(); s1.pop(); }
            if (!s2.empty()) { sum += s2.top(); s2.pop(); }
            head = new ListNode(sum % 10, head);   // prepend: result is built most significant first
            carry = sum / 10;
        }
        return head;
    }
};
// ---- tests ----
ListNode* build(const vector<int>& v) { ListNode* h = nullptr; for (int i = (int)v.size() - 1; i >= 0; i--) h = new ListNode(v[i], h); return h; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
vector<int> bruteAdd(vector<int> a, vector<int> b) {   // schoolbook addition on reversed vectors
    reverse(a.begin(), a.end()); reverse(b.begin(), b.end());
    vector<int> r; int c = 0;
    for (size_t i = 0; i < max(a.size(), b.size()) || c; i++) {
        int s = c + (i < a.size() ? a[i] : 0) + (i < b.size() ? b[i] : 0);
        r.push_back(s % 10); c = s / 10;
    }
    reverse(r.begin(), r.end()); return r;
}
int main() {
    bool ok = true;
    ok &= toVec(Solution().addTwoNumbers(build({7,2,4,3}), build({5,6,4}))) == vector<int>({7,8,0,7});
    ok &= toVec(Solution().addTwoNumbers(build({2,4,3}), build({5,6,4}))) == vector<int>({8,0,7});
    ok &= toVec(Solution().addTwoNumbers(build({0}), build({0}))) == vector<int>({0});
    mt19937 rng(23);
    for (int it = 0; it < 300 && ok; it++) {
        auto gen = [&]() { int n = 1 + rng() % 12; vector<int> v(n); for (auto& x : v) x = rng() % 10; if (n > 1 && v[0] == 0) v[0] = 1 + rng() % 9; if (rng() % 3 == 0) for (auto& x : v) x = 9; return v; };
        auto a = gen(), b = gen();
        if (toVec(Solution().addTwoNumbers(build(a), build(b))) != bruteAdd(a, b)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 445" : "FAIL 445") << "\n";
}
