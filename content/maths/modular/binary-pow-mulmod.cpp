/*
  *Description:* Binary pow using mulmod, mulmod can be changed.
  *Requires:* `maths/modular/mulmod.cpp`
  *Alternative to:* `maths/modular/binary-pow.cpp` (both define `binpow` for `ll`)
  *Status:* Stress-tested
*/
ll binpow(ll b, ll e, ll m){
  if(!e)return 1;
  ll q=binpow(b,e/2,m);q=mulmod(q,q,m);
  return e&1?mulmod(b,q,m):q;
}
