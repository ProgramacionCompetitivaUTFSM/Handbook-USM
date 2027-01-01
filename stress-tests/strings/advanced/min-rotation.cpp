#include "strings/advanced/min-rotation.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 3000; it++) {
    int n = rnd(1, 20), alphabet = rnd(1, 3);
    string s(n, 'a');
    for (char &c : s) c += rnd(0, alphabet - 1);
    string expected = s, rotated = s;
    for (int i = 0; i < n; i++) {
      rotate(rotated.begin(), rotated.begin() + 1, rotated.end());
      expected = min(expected, rotated);
    }
    string input = s;  // minRotation appends a copy to its argument
    CHECK(minRotation(input) == expected);
  }
}
