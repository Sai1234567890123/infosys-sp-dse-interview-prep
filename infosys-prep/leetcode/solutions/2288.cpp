// LC 2288 Apply Discount to Prices
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string discountPrices(string sentence, int discount) {
        stringstream ss(sentence);
        string word, res;
        while (ss >> word) {
            bool price = word.size() > 1 && word[0] == '$' &&
                         all_of(word.begin() + 1, word.end(), ::isdigit); // "$" + digits only
            if (price) {
                long long v = stoll(word.substr(1));
                long long cents = v * (100 - discount); // price * (100-d)/100 dollars = v*(100-d) cents, exact
                string frac = to_string(cents % 100);
                if (frac.size() < 2) frac = "0" + frac;
                word = "$" + to_string(cents / 100) + "." + frac;
            }
            if (!res.empty()) res += ' ';
            res += word;
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](string s, int d, string e) { if (Solution().discountPrices(s, d) != e) ok = false, cout << "FAIL 2288 ex\n"; };
    chk("there are $1 $2 and 5$ candies in the shop", 50, "there are $0.50 $1.00 and 5$ candies in the shop");
    chk("1 2 $3 4 $5 $6 7 8$ $9 $10$", 100, "1 2 $0.00 4 $0.00 $0.00 7 8$ $0.00 $10$");
    chk("$9999999999 $", 1, "$9899999999.01 $");
    if (ok) cout << "OK 2288\n";
}
