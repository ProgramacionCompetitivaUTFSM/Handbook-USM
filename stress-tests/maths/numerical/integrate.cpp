// The expected area comes from the exact antiderivative of polynomials and
// of a few elementary functions, including a nested (double) integral.
#include "maths/numerical/integrate.cpp"
#include "stress.h"
using stress::rnd;

int main() {
  for (int it = 0; it < 3000; it++) {
    vector<ld> c(rnd(1, 7));
    for (ld &v : c) v = rnd(-5, 5);
    ld a = (ld)rnd(-300, 300) / 100, b = a + (ld)rnd(0, 300) / 100;
    auto f = [&](ld x) {
      ld res = 0;
      for (int i = c.size() - 1; i >= 0; i--) res = res * x + c[i];
      return res;
    };
    ld expected = 0;
    for (int i = 0; i < (int)c.size(); i++)
      expected += c[i] * (powl(b, i + 1) - powl(a, i + 1)) / (i + 1);
    CHECK(abs(integrate(a, b, f) - expected) < 1e-6);
  }
  for (int it = 0; it < 200; it++) {
    ld a = (ld)rnd(0, 300) / 100, b = a + (ld)rnd(1, 300) / 100;
    CHECK(abs(integrate(a, b, [](ld x) { return sinl(x); }) - (cosl(a) - cosl(b))) < 1e-6);
    CHECK(abs(integrate(a, b, [](ld x) { return expl(x); }) - (expl(b) - expl(a))) < 1e-6);
    CHECK(abs(integrate(a, b, [](ld x) { return sqrtl(x); })
      - (powl(b, 1.5) - powl(a, 1.5)) * 2 / 3) < 1e-6);
  }
  // The volume of the unit sphere.
  ld volume = integrate(-1, 1, [](ld x) {
    return integrate(-1, 1, [x](ld y) { return 2 * sqrtl(max(0.0L, 1 - x * x - y * y)); }, 1e-6);
  }, 1e-5);
  CHECK(abs(volume - 4 * pi / 3) < 1e-3);
}
