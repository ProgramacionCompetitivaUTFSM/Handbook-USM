// findAll lists, for every position of the text, the patterns that start
// there. find gives the longest pattern that ends at every position.
// Repeated patterns are allowed.
#include "strings/pattern-matching/aho-corasick.cpp"
#include "stress.h"
using stress::rnd;

string random_string(int len, int alphabet) {
  string s(len, 'a');
  for (char &c : s) c += rnd(0, alphabet - 1);
  return s;
}

int main() {
  for (int it = 0; it < 2000; it++) {
    int alphabet = rnd(1, 3), k = rnd(1, 6);
    vector<string> patterns(k);
    for (auto &p : patterns) p = random_string(rnd(1, 4), alphabet);
    string text = random_string(rnd(0, 25), alphabet);
    AhoCorasick ac(patterns);

    vector<vector<int>> all = ac.findAll(patterns, text);
    CHECK(all.size() == text.size());
    for (int i = 0; i < (int)text.size(); i++) {
      vector<int> expected;
      for (int j = 0; j < k; j++)
        if (text.compare(i, patterns[j].size(), patterns[j]) == 0) expected.push_back(j);
      sort(all[i].begin(), all[i].end());
      CHECK(all[i] == expected);
    }

    vector<int> longest = ac.find(text);
    for (int i = 0; i < (int)text.size(); i++) {
      int best = 0;  // length of the longest pattern that ends at i
      for (auto &p : patterns)
        if ((int)p.size() <= i + 1 && text.compare(i + 1 - p.size(), p.size(), p) == 0)
          best = max(best, (int)p.size());
      CHECK((longest[i] == -1) == (best == 0));
      if (best) CHECK((int)patterns[longest[i]].size() == best);
    }
  }
}
