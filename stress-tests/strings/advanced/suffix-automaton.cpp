// The automaton must accept exactly the substrings of s, and its states
// must count the distinct substrings.
#include "strings/advanced/suffix-automaton.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 1000; it++) {
    int n = rnd(1, 25), alphabet = rnd(1, 3);
    string s(n, 'a');
    for (char &c : s) c += rnd(0, alphabet - 1);
    set<string> substrings;
    for (int i = 0; i < n; i++)
      for (int len = 1; i + len <= n; len++) substrings.insert(s.substr(i, len));
    SuffixAutomaton sam(s);
    ll distinct = 0;
    for (int v = 1; v < (int)sam.st.size(); v++)
      distinct += sam.st[v].len - sam.st[sam.st[v].link].len;
    CHECK(distinct == (ll)substrings.size());
    for (int q = 0; q < 50; q++) {
      string t(rnd(1, 6), 'a');
      for (char &c : t) c += rnd(0, alphabet - 1);
      int state = 0;
      for (char c : t) {
        state = sam.st[state].next[c - 'a'];
        if (state == -1) break;
      }
      CHECK((state != -1) == (substrings.count(t) > 0));
    }
  }
}
