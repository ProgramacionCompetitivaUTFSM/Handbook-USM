// The parent array must describe a valid centroid tree: in every piece the
// centroid is the only node whose parent is the centroid of the piece
// above, and removing it leaves pieces of at most half the size.
#include "graphs/trees/centroid-decomposition.cpp"
#include "stress.h"
using stress::rnd;

vector<vector<int>> adj;
vector<int> parent_of;

void verify(vector<int> piece, int above) {
  int centroid = -1;
  for (int v : piece)
    if (parent_of[v] == above) {
      CHECK(centroid == -1);
      centroid = v;
    }
  CHECK(centroid != -1);
  set<int> left(piece.begin(), piece.end());
  left.erase(centroid);
  while (!left.empty()) {
    vector<int> part = {*left.begin()};
    left.erase(left.begin());
    for (int i = 0; i < (int)part.size(); i++)
      for (int to : adj[part[i]])
        if (left.count(to)) left.erase(to), part.push_back(to);
    CHECK(2 * part.size() <= piece.size());
    verify(part, centroid);
  }
}

int main() {
  for (int it = 0; it < 1000; it++) {
    int n = rnd(1, 30);
    adj.assign(n, {});
    for (int i = 1; i < n; i++) {
      int p = rnd(max(0, i - (int)rnd(1, 3)), i - 1);
      adj[p].push_back(i), adj[i].push_back(p);
    }
    centroid_decomp cd(adj);
    parent_of = cd.parent;
    vector<int> all(n);
    iota(all.begin(), all.end(), 0);
    verify(all, -1);
  }
}
