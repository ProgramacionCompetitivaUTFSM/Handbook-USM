#include "strings/advanced/manacher.cpp"
#include "stress.h"
using stress::rnd;

bool is_palindrome(const string &s, int l, int r) {
  for (; l < r; l++, r--) if (s[l] != s[r]) return false;
  return true;
}

int main() {
  for (int it = 0; it < 2000; it++) {
    int n = rnd(1, 30), alphabet = rnd(1, 3);
    string s(n, 'a');
    for (char &c : s) c += rnd(0, alphabet - 1);
    manacher<string> m(s);
    for (int i = 0; i < n; i++) {
      // odd[i]: number of palindromes centered at i.
      // even[i]: number of palindromes centered between i - 1 and i.
      int odd = 0, even = 0;
      while (i - odd >= 0 && i + odd < n && is_palindrome(s, i - odd, i + odd)) odd++;
      while (i - even - 1 >= 0 && i + even < n && is_palindrome(s, i - even - 1, i + even)) even++;
      CHECK(m.odd[i] == odd);
      CHECK(m.even[i] == even);
      auto [l, r] = m.get(i);
      CHECK(is_palindrome(s, l, r));
      CHECK(r - l + 1 == max(2 * odd - 1, 2 * even));
    }
  }
}
