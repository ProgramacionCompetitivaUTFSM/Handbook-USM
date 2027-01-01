/*
 *Description:* Calculate$space ^(b)a mod m$
 *Requires:* `maths/number-theory/euler-phi.cpp`, `maths/modular/binary-pow.cpp`
 *Status:* Stress-tested, tested on Yosupo
*/
map<ll, ll> memophi;
ll tetration(ll a, ll b, ll m) {
  if (m == 1) return 0;
  if (a == 0) return (b+1) % 2 % m;
  if (a == 1 or b == 0) return 1;
  if (b == 1) return a % m;
  if (b == 2) return binpow(a, a, m);
  if (a == 2 and b == 3) return 16 % m;
  if (a == 2 and b == 4) return 65536 % m;
  if (memophi.find(m) == memophi.end()) 
    memophi[m] = phi(m);
  ll tot = memophi[m];
  ll n = tetration(a, b-1, tot);
  return binpow(a, (n < tot ? n + tot : n), m);
}