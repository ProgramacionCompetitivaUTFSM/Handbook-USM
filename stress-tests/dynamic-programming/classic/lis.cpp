// LIS returns the indices of one longest non-decreasing subsequence.
// Brute force: the quadratic DP.
#include "dynamic-programming/classic/lis.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 3000; it++) {
    int n = rnd(0, 25), range = rnd(1, 10);
    vector<int> s(n);
    for (int &x : s) x = rnd(-range, range);
    vector<int> best(n, 1);
    int expected = 0;
    for (int i = 0; i < n; i++) {
      for (int j = 0; j < i; j++)
        if (s[j] <= s[i]) best[i] = max(best[i], best[j] + 1);
      expected = max(expected, best[i]);
    }
    vector<int> ans = LIS(s);
    CHECK((int)ans.size() == expected);
    for (int i = 0; i + 1 < (int)ans.size(); i++) {
      CHECK(ans[i] < ans[i + 1]);
      CHECK(s[ans[i]] <= s[ans[i + 1]]);
    }
    // The loop that the file gives, commented out, to turn the indices
    // into values.
    vector<int> values = ans;
    for (int i = 0; i < (int)values.size(); i++)
      values[i] = s[values[i]];
    CHECK(is_sorted(values.begin(), values.end()));
    for (int i = 0; i < (int)ans.size(); i++) CHECK(values[i] == s[ans[i]]);
  }
}
