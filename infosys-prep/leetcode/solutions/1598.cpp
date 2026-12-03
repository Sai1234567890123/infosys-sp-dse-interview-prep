// LC 1598 Crawler Log Folder
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(vector<string>& logs) {
        int depth = 0;                              // only the depth matters, not the folder names
        for (auto& op : logs) {
            if (op == "../") depth = max(0, depth - 1);   // can't go above main folder
            else if (op != "./") depth++;                // "x/" goes one level down
        }
        return depth;                               // each "../" from here brings us one level up
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<string>> in = {{"d1/","d2/","../","d21/","./"},{"d1/","d2/","./","d3/","../","d31/"},{"d1/","../","../","../"}};
    vector<int> out = {2,3,0};
    for (int i = 0; i < 3; i++) if (Solution().minOperations(in[i]) != out[i]) { ok = false; cout << "FAIL 1598 ex" << i + 1 << "\n"; }
    if (ok) cout << "OK 1598\n";
}
