// LC 1758 Minimum Changes To Make Alternating Binary String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(string s) {
        int diff0 = 0;                                   // changes to reach "0101..."
        for (int i = 0; i < (int)s.size(); i++)
            if (s[i] - '0' != i % 2) diff0++;
        return min(diff0, (int)s.size() - diff0);        // "1010..." needs exactly the other positions changed
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<string> in = {"0100","10","1111"}; vector<int> out = {1,0,2};
    for (int i = 0; i < 3; i++) if (Solution().minOperations(in[i]) != out[i]) { ok = false; cout << "FAIL 1758 ex" << i + 1 << "\n"; }
    if (ok) cout << "OK 1758\n";
}
