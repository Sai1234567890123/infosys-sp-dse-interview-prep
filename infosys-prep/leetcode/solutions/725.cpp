// LC 725 Split Linked List in Parts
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
    vector<ListNode*> splitListToParts(ListNode* head, int k) {
        int n = 0;
        for (ListNode* p = head; p; p = p->next) n++;
        int base = n / k, extra = n % k;        // first 'extra' parts get one more node
        vector<ListNode*> parts(k, nullptr);
        ListNode* cur = head;
        for (int i = 0; i < k && cur; i++) {
            parts[i] = cur;
            int size = base + (i < extra ? 1 : 0);
            for (int j = 1; j < size; j++) cur = cur->next;   // move to the last node of this part
            ListNode* nxt = cur->next;
            cur->next = nullptr;                               // cut
            cur = nxt;
        }
        return parts;
    }
};
// ---- tests ----
ListNode* build(const vector<int>& v) { ListNode d, *t = &d; for (int x : v) t = t->next = new ListNode(x); return d.next; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
vector<vector<int>> run(const vector<int>& v, int k) { vector<vector<int>> r; for (auto p : Solution().splitListToParts(build(v), k)) r.push_back(toVec(p)); return r; }
int main() {
    bool ok = true;
    if (run({1,2,3}, 5) != vector<vector<int>>{{1},{2},{3},{},{}}) { ok = false; cout << "FAIL 725 ex1\n"; }
    if (run({1,2,3,4,5,6,7,8,9,10}, 3) != vector<vector<int>>{{1,2,3,4},{5,6,7},{8,9,10}}) { ok = false; cout << "FAIL 725 ex2\n"; }
    mt19937 rng(725);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 15, k = rng() % 6 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 100;
        auto r = run(v, k);
        // check: k parts, concatenation equals v, sizes non-increasing and differ by at most 1
        bool good = (int)r.size() == k; vector<int> cat;
        for (int i = 0; i < (int)r.size(); i++) { cat.insert(cat.end(), r[i].begin(), r[i].end()); if (i && r[i].size() > r[i - 1].size()) good = false; }
        if (!r.empty() && r[0].size() - r.back().size() > 1) good = false;
        if (cat != v || !good) { ok = false; cout << "FAIL 725 brute\n"; }
    }
    if (ok) cout << "OK 725\n";
}
