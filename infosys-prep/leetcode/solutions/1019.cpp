// LC 1019 Next Greater Node In Linked List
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
    vector<int> nextLargerNodes(ListNode* head) {
        vector<int> vals;
        for (ListNode* p = head; p; p = p->next) vals.push_back(p->val);   // copy to an array
        vector<int> ans(vals.size(), 0);
        stack<int> st;                              // indices still waiting for a greater value (values decreasing)
        for (int i = 0; i < (int)vals.size(); i++) {
            while (!st.empty() && vals[st.top()] < vals[i]) {   // vals[i] is their next greater
                ans[st.top()] = vals[i];
                st.pop();
            }
            st.push(i);
        }
        return ans;                                 // indices left on the stack keep 0
    }
};
// ---- tests ----
ListNode* build(const vector<int>& v) { ListNode* h = nullptr; for (int i = (int)v.size() - 1; i >= 0; i--) h = new ListNode(v[i], h); return h; }
vector<int> brute(const vector<int>& v) { vector<int> r(v.size(), 0); for (size_t i = 0; i < v.size(); i++) for (size_t j = i + 1; j < v.size(); j++) if (v[j] > v[i]) { r[i] = v[j]; break; } return r; }
int main() {
    bool ok = true;
    ok &= Solution().nextLargerNodes(build({2,1,5})) == vector<int>({5,5,0});
    ok &= Solution().nextLargerNodes(build({2,7,4,3,5})) == vector<int>({7,0,5,5,0});
    if (!ok) { cout << "FAIL 1019 examples\n"; return 0; }
    mt19937 rng(157);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 15; vector<int> v(n); for (auto &x : v) x = 1 + rng() % 8;
        if (Solution().nextLargerNodes(build(v)) != brute(v)) { cout << "FAIL 1019 brute\n"; return 0; }
    }
    cout << "OK 1019\n";
}
