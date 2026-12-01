// LC 2075 Decode the Slanted Ciphertext
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string decodeCiphertext(string encodedText, int rows) {
        int len = encodedText.size(), cols = len / rows;
        string res;
        for (int c = 0; c < cols; c++)                   // each diagonal starts in row 0, column c
            for (int r = 0; r < rows && c + r < cols; r++)
                res += encodedText[r * cols + c + r];    // cell (r, c+r) in row-major order
        while (!res.empty() && res.back() == ' ') res.pop_back();   // padding spaces at the end
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().decodeCiphertext("ch   ie   pr", 3) == "cipher";
    ok &= Solution().decodeCiphertext("iveo    eed   l te   olc", 4) == "i love leetcode";
    ok &= Solution().decodeCiphertext("coding", 1) == "coding";
    ok &= Solution().decodeCiphertext("", 5) == "";
    cout << (ok ? "OK 2075" : "FAIL 2075") << "\n";
}
