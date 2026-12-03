// LC 2181 Merge Nodes in Between Zeros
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
    ListNode* mergeNodes(ListNode* head) {
        ListNode* write = head;                    // the zero that opens the current segment will hold its sum
        int sum = 0;
        for (ListNode* cur = head->next; cur; cur = cur->next) {
            if (cur->val != 0) { sum += cur->val; continue; }
            write->val = sum;                      // closing zero reached: store the segment sum
            sum = 0;
            write->next = cur->next ? cur : nullptr;   // reuse this zero for the next segment (if any)
            write = cur;
        }
        return head;
    }
};
// ---- tests ----
ListNode* build(const vector<int>& v) { ListNode d; ListNode* t = &d; for (int x : v) { t->next = new ListNode(x); t = t->next; } return d.next; }
vector<int> toVec(ListNode* h) { vector<int> v; while (h) { v.push_back(h->val); h = h->next; } return v; }
int main() {
    bool ok = true;
    if (toVec(Solution().mergeNodes(build({0,3,1,0,4,5,2,0}))) != vector<int>{4,11}) ok = false;
    if (toVec(Solution().mergeNodes(build({0,1,0,3,0,2,2,0}))) != vector<int>{1,3,4}) ok = false;
    mt19937 rng(139);
    for (int it = 0; it < 300 && ok; it++) {
        int segs = 1 + rng() % 5; vector<int> v{0}, e;
        for (int s = 0; s < segs; s++) { int len = 1 + rng() % 4, sum = 0; for (int i = 0; i < len; i++) { int x = 1 + rng() % 9; v.push_back(x); sum += x; } v.push_back(0); e.push_back(sum); }
        if (toVec(Solution().mergeNodes(build(v))) != e) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2181" : "FAIL 2181") << "\n";
}
