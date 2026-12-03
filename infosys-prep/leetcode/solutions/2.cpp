// LC 2 Add Two Numbers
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
        ListNode dummy;
        ListNode* tail = &dummy;
        int carry = 0;
        while (l1 || l2 || carry) {                 // digits are stored least significant first
            int sum = carry;
            if (l1) { sum += l1->val; l1 = l1->next; }
            if (l2) { sum += l2->val; l2 = l2->next; }
            tail->next = new ListNode(sum % 10);
            tail = tail->next;
            carry = sum / 10;
        }
        return dummy.next;
    }
};
// ---- tests ----
ListNode* make(const vector<int>& v) { ListNode* h = nullptr; for (int i = (int)v.size() - 1; i >= 0; i--) h = new ListNode(v[i], h); return h; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
vector<int> digits(long long x) { vector<int> v; do { v.push_back(x % 10); x /= 10; } while (x); return v; }
int main() {
    bool ok = true;
    vector<vector<int>> a = {{2,4,3},{0},{9,9,9,9,9,9,9}}, b = {{5,6,4},{0},{9,9,9,9}}, out = {{7,0,8},{0},{8,9,9,9,0,0,0,1}};
    for (int i = 0; i < 3; i++) if (toVec(Solution().addTwoNumbers(make(a[i]), make(b[i]))) != out[i]) { ok = false; cout << "FAIL 2 ex" << i + 1 << "\n"; }
    if (ok) cout << "OK 2\n";
}
