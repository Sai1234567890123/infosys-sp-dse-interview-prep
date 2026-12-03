// LC 23 Merge k Sorted Lists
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
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        // min-heap of the current head of every list, ordered by value
        auto cmp = [](ListNode* a, ListNode* b) { return a->val > b->val; };
        priority_queue<ListNode*, vector<ListNode*>, decltype(cmp)> pq(cmp);
        for (ListNode* h : lists) if (h) pq.push(h);
        ListNode dummy; ListNode* tail = &dummy;
        while (!pq.empty()) {
            ListNode* x = pq.top(); pq.pop();     // smallest remaining value overall
            tail->next = x; tail = x;
            if (x->next) pq.push(x->next);        // its successor becomes that list's new head
        }
        tail->next = nullptr;
        return dummy.next;
    }
};
// ---- tests ----
ListNode* build(const vector<int>& v) { ListNode d; ListNode* t = &d; for (int x : v) { t->next = new ListNode(x); t = t->next; } return d.next; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
vector<int> run(const vector<vector<int>>& in) { vector<ListNode*> ls; for (auto &v : in) ls.push_back(build(v)); return toVec(Solution().mergeKLists(ls)); }
int main() {
    bool ok = true;
    ok &= run({{1,4,5},{1,3,4},{2,6}}) == vector<int>({1,1,2,3,4,4,5,6});
    ok &= run({}) == vector<int>();
    ok &= run({{}}) == vector<int>();
    mt19937 rng(1);
    for (int it = 0; it < 300 && ok; it++) {
        int k = rng() % 6; vector<vector<int>> in(k); vector<int> all;
        for (auto &v : in) { int len = rng() % 6; for (int t = 0; t < len; t++) v.push_back((int)(rng() % 21) - 10); sort(v.begin(), v.end()); all.insert(all.end(), v.begin(), v.end()); }
        sort(all.begin(), all.end());
        if (run(in) != all) ok = false;
    }
    cout << (ok ? "OK 23" : "FAIL 23") << "\n";
}
