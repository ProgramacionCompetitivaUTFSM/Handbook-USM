/*
 *Description:* SCC in $O(V + E)$
 *Status:* Tested on CSES
*/
struct kosaraju{

  int n,k;
  vector<int> topsort, comp;
  vector<bool> visited;
  vector<vector<int>> g,gt,cond;

  void dfs1(int u){ // Topsort vertexs
    if(visited[u]) return;
    visited[u] = true;
    for(int v: g[u]) dfs1(v);
    topsort.push_back(u);
  }

  void dfs2(int u, int c){ // Dfs over gt to get scc's ids
    if(visited[u]) return;
    visited[u] = true;
    comp[u] = c;
    for(int v: gt[u]) dfs2(v,c);
  }

  void condense(){ // Condensed graph
    cond.resize(k);
    for (int u=0; u<n; u++) for (int v : g[u])
      if (comp[u] != comp[v]) cond[comp[u]].push_back(comp[v]);
    return;
  }

  kosaraju(vector<vector<int>> &adj):g(adj),n(size(adj)),gt(size(adj),vector<int>()){
    comp.assign(n,-1); visited.assign(n,false);
    for(int u=0; u<n; u++){
      for(int v: g[u]) gt[v].push_back(u);
    }
    for(int u=0; u<n; u++) dfs1(u);
    visited.assign(n,false); k=0;
    for(int u=n-1; u>=0; u--){
      if(!visited[topsort[u]]){
        dfs2(topsort[u],k);
        k++;
      }
    }
  }

};