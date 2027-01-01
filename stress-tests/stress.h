// Helpers for the stress tests. The runner includes the template (without
// its main) before every test, so ll, ld and <bits/stdc++.h> are available.
// The seed is fixed: a failure reproduces on every run.
namespace stress {
mt19937_64 rng(20260101);
// Uniform integer in [lo, hi].
ll rnd(ll lo, ll hi) { return lo + (ll)(rng() % (unsigned long long)(hi - lo + 1)); }
}
#define CHECK(cond) \
  do { \
    if (!(cond)) { \
      fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); \
      exit(1); \
    } \
  } while (0)
