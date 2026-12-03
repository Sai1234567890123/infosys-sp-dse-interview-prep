// LC 1171 Remove Zero Sum Consecutive Nodes from Linked List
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
    ListNode* removeZeroSumSublists(ListNode* head) {
        ListNode dummy(0, head);
        unordered_map<int, ListNode*> last;     // prefix sum -> LAST node with that prefix sum
        int sum = 0;
        for (ListNode* cur = &dummy; cur; cur = cur->next) { sum += cur->val; last[sum] = cur; }
        // equal prefix sums at nodes a and b mean the nodes after a up to b sum to 0: jump over them
        sum = 0;
        for (ListNode* cur = &dummy; cur; cur = cur->next) { sum += cur->val; cur->next = last[sum]->next; }
        return dummy.next;
    }
};
// ---- tests ----
ListNode* build(vector<int> v) { ListNode d; ListNode* t = &d; for (int x : v) t = t->next = new ListNode(x); return d.next; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
// brute: all final lists reachable by repeatedly deleting zero-sum runs
set<vector<int>> finals(vector<int> a) {
    set<vector<int>> res, seen; vector<vector<int>> st{a}; seen.insert(a);
    while (!st.empty()) { auto v = st.back(); st.pop_back(); bool any = false;
        for (int i = 0; i < (int)v.size(); i++) { int s = 0; for (int j = i; j < (int)v.size(); j++) { s += v[j]; if (s == 0) { any = true; vector<int> w(v.begin(), v.begin() + i); w.insert(w.end(), v.begin() + j + 1, v.end()); if (seen.insert(w).second) st.push_back(w); } } }
        if (!any) res.insert(v); }
    return res;
}
int main() {
    bool ok = true;
    { auto r = toVec(Solution().removeZeroSumSublists(build({1,2,-3,3,1}))); ok &= (r == vector<int>{3,1} || r == vector<int>{1,2,1}); }
    ok &= toVec(Solution().removeZeroSumSublists(build({1,2,3,-3,4}))) == vector<int>{1,2,4};
    ok &= toVec(Solution().removeZeroSumSublists(build({1,2,3,-3,-2}))) == vector<int>{1};
    mt19937 rng(14);
    for (int t = 0; t < 300 && ok; t++) { int n = 1 + rng() % 7; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 7) - 3;
        auto r = toVec(Solution().removeZeroSumSublists(build(a))); ok &= finals(a).count(r) > 0; }
    puts(ok ? "OK 1171" : "FAIL 1171");
}
