/*
 *Description:* Minimum spanning tree in $O(E log E)$. `G[i]` holds the pairs (neighbor, cost) of node $i$. Returns the cost and leaves the chosen edges in `tree`
 *Requires:* `data-structures/union-find/union-find.cpp`
 *Status:* Stress-tested
*/
struct Edge {
  int a; int b; ll w;
  Edge(int a_, int b_, ll w_) : a(a_), b(b_), w(w_) {}
};
bool c_edge(Edge &a, Edge &b) { return a.w < b.w; }
ll Kruskal(vector<vector<pair<int, ll>>> &G, vector<Edge> &tree) {
  int n = G.size();
  union_find sets(n);
  vector<Edge> edges;
  for(int i = 0; i < n; i++) {
    for(auto eg : G[i]) {
      // node i to node eg.first with cost eg.second
      edges.emplace_back(i, eg.first, eg.second);
    }
  }
  sort(edges.begin(), edges.end(), c_edge);
  ll min_cost = 0;
  for(Edge e : edges) {
    if(sets.sameSet(e.a, e.b) != true) {
      tree.emplace_back(e.a, e.b, e.w);
      min_cost += e.w;
      sets.unionSet(e.a, e.b);
    }
  }
  return min_cost;
}
