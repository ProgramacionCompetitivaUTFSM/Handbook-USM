// Brute force: try every floor for the next drop.
#include "dynamic-programming/classic/egg-drop.cpp"
#include "stress.h"

int main() {
  const int H = 60, K = 8;
  // best[h][k]: attempts needed in the worst case with h floors and k eggs.
  vector<vector<ll>> best(H + 1, vector<ll>(K + 1, 0));
  for (int h = 1; h <= H; h++) {
    best[h][0] = INF;
    for (int k = 1; k <= K; k++) {
      best[h][k] = INF;
      for (int x = 1; x <= h; x++)
        best[h][k] = min(best[h][k], 1 + max(best[x - 1][k - 1], best[h - x][k]));
    }
  }
  for (int h = 0; h <= H; h++)
    for (int k = 1; k <= K; k++) {
      CHECK(egg_drop(h, k) == best[h][k]);
      if (h >= 1) CHECK(egg_drop_fast(h, k) == best[h][k]);
    }
}
