/*
 *Description:* SCC in $O(V + E)$
 *Status:* Stress-tested, tested on CSES
*/
struct kosaraju{

  int n,k;
  vector<int> topsort, comp, visited;
  vector<vector<int>> g, gt, cond;

  void dfs_topsort(int u){
    if(visited[u]==1) return;
    visited[u] = 1;
    for(int v: g[u]) dfs_topsort(v);
    topsort.push_back(u);
  }

  void dfs_comp(int u, int c){
    if(visited[u]==1) return;
    visited[u] = 1; comp[u] = c;
    for(int v: gt[u]) dfs_comp(v,c);
  }

  void condense(){
    cond.resize(k);
    for(int u=0; u<n; u++) for(int v : g[u])
      if(comp[u] != comp[v]) cond[comp[u]].push_back(comp[v]);
    return;
  }

  kosaraju(int N) : g(N), n(N) ,gt(N) {}

  void add_edge(int u, int v){
    g[u].push_back(v); gt[v].push_back(u);
  }

  int scc(){
    comp.assign(n,-1); visited.assign(n,0);
    for(int u=0; u<n; u++) dfs_topsort(u);
    visited.assign(n,0); k=0;
    for(int u=n-1; u>=0; u--)
      if(visited[topsort[u]]==0){
        dfs_comp(topsort[u],k);
        k++;
      }
    return k;
  }

};