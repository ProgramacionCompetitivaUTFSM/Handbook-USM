// The optimum is the best vertex. Every vertex comes from n tight
// constraints, solved exactly with Cramer's rule. Since x >= 0, a feasible
// problem has a vertex. It is unbounded if a direction d >= 0 with A d <= 0
// and sum(d) = 1 improves the objective, and those form a polytope too.
#include "maths/linear-algebra/simplex.cpp"
#include "stress.h"
using stress::rnd;
using row = vector<ll>;

ll det(vector<row> a) {
  int n = a.size();
  if (n == 1) return a[0][0];
  ll res = 0;
  for (int j = 0; j < n; j++) {
    vector<row> sub;
    for (int i = 1; i < n; i++) {
      row r;
      for (int k = 0; k < n; k++) if (k != j) r.push_back(a[i][k]);
      sub.push_back(r);
    }
    res += (j % 2 ? -1 : 1) * a[0][j] * det(sub);
  }
  return res;
}

// Maximum of c x over the vertices of {g x <= h}. Returns false if none.
bool best_vertex(const vector<row> &g, const row &h, const row &c, double &best) {
  int k = g.size(), n = c.size();
  bool found = false;
  for (int mask = 0; mask < 1 << k; mask++) {
    if (__builtin_popcount(mask) != n) continue;
    vector<row> a;
    row b;
    for (int i = 0; i < k; i++) if (mask >> i & 1) a.push_back(g[i]), b.push_back(h[i]);
    ll q = det(a);
    if (q == 0) continue;
    row p(n);
    for (int j = 0; j < n; j++) {
      vector<row> t = a;
      for (int i = 0; i < n; i++) t[i][j] = b[i];
      p[j] = det(t) * (q < 0 ? -1 : 1);
    }
    q = abs(q);
    bool feasible = true;
    for (int i = 0; i < k; i++)
      feasible &= inner_product(p.begin(), p.end(), g[i].begin(), 0LL) <= h[i] * q;
    if (!feasible) continue;
    double value = (double)inner_product(p.begin(), p.end(), c.begin(), 0LL) / q;
    if (!found || value > best) best = value;
    found = true;
  }
  return found;
}

template<class T>
void check_problem(const vector<row> &a, const row &b, const row &c) {
  int m = a.size(), n = c.size();
  vector<row> g = a;
  row h = b;
  for (int j = 0; j < n; j++) {
    row r(n);
    r[j] = -1;
    g.push_back(r), h.push_back(0);
  }
  double best = 0, slope = 0;
  bool feasible = best_vertex(g, h, c, best);
  row zero(g.size());
  g.push_back(row(n, 1)), zero.push_back(1);
  g.push_back(row(n, -1)), zero.push_back(-1);
  bool unbounded = best_vertex(g, zero, c, slope) && slope > 1e-9;

  // Each constraint is divided by a random number, so that the solver has to
  // round. The problem stays the same.
  vector<vector<T>> ta;
  vector<T> tb;
  for (int i = 0; i < m; i++) {
    T scale = rnd(1, 7);
    ta.emplace_back(a[i].begin(), a[i].end());
    for (T &v : ta[i]) v /= scale;
    tb.push_back(b[i] / scale);
  }
  lp_solver<T> lp(ta, tb, vector<T>(c.begin(), c.end()));
  vector<T> x;
  T value = lp.solve(x);
  if (!feasible) {
    CHECK(value == -lp.inf);
    return;
  }
  CHECK((int)x.size() == n);
  for (T v : x) CHECK(v >= -1e-6);
  for (int i = 0; i < m; i++) {
    T sum = 0;
    for (int j = 0; j < n; j++) sum += a[i][j] * x[j];
    CHECK(sum <= b[i] + 1e-6);
  }
  if (unbounded) {
    CHECK(value == lp.inf);
    return;
  }
  CHECK(abs(value - best) < 1e-6);
  T sum = 0;
  for (int j = 0; j < n; j++) sum += c[j] * x[j];
  CHECK(abs(sum - best) < 1e-6);
}

int main() {
  for (int it = 0; it < 4000; it++) {
    int n = rnd(1, 3), m = rnd(0, 4), limit = rnd(1, 5);
    vector<row> a(m, row(n));
    row b(m), c(n);
    for (row &r : a) for (ll &v : r) v = rnd(-limit, limit);
    for (ll &v : b) v = rnd(-limit, limit);
    for (ll &v : c) v = rnd(-limit, limit);
    if (it % 2) check_problem<double>(a, b, c);
    else check_problem<ld>(a, b, c);
  }
}
