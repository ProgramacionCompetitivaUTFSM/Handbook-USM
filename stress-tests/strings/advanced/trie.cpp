// search(s) counts how many times s was inserted. Brute force: a map.
#include "strings/advanced/trie.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 500; it++) {
    int alphabet = rnd(1, 3);
    trie t;
    map<string, ll> count;
    for (int q = 0; q < 100; q++) {
      string s(rnd(0, 5), 'a');
      for (char &c : s) c += rnd(0, alphabet - 1);
      if (rnd(0, 1)) t.insert(s), count[s]++;
      else CHECK(t.search(s) == (count.count(s) ? count[s] : 0));
    }
  }
}
