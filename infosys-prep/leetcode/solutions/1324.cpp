// LC 1324 Print Words Vertically
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> printVertically(string s) {
        vector<string> words;
        stringstream ss(s); string w; size_t mx = 0;
        while (ss >> w) { words.push_back(w); mx = max(mx, w.size()); }
        vector<string> res(mx);
        for (size_t r = 0; r < mx; r++) {
            for (auto& x : words) res[r] += r < x.size() ? x[r] : ' ';   // pad short words with spaces
            while (res[r].back() == ' ') res[r].pop_back();             // no trailing spaces
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().printVertically("HOW ARE YOU") == vector<string>({"HAY","ORO","WEU"});
    ok &= Solution().printVertically("TO BE OR NOT TO BE") == vector<string>({"TBONTB","OEROOE","   T"});
    ok &= Solution().printVertically("CONTEST IS COMING") == vector<string>({"CIC","OSO","N M","T I","E N","S G","T"});
    cout << (ok ? "OK 1324" : "FAIL 1324") << "\n";
}
