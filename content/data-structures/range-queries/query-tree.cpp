/*
 *Description:* Allow us to solve dynamic conectivity offline
 *Requires:* `data-structures/union-find/union-find-rollback.cpp`
 *Status:* Stress-tested
*/
struct edge_query{
  int v,u;
  bool status;
  edge_query(int _v,int _u) : v(_v),u(_u) {};
};
struct query_tree{
  vector<vector<edge_query>> tree;
  int size;
  // rollback structure
  union_find_rb uf;
  query_tree(int _size,int n) : size(_size) {uf = union_find_rb(n); tree.resize(4*_size + 4);}
  void addTree(int v,int l,int r,int ul,int ur, edge_query& q){
    if(ul > ur) return;
    if(l == ul && ur == r){tree[v].push_back(q); return; }
    int mid = (l + r)/2;
    addTree(2*v,l,mid,ul,min(ur,mid),q);
    addTree(2*v + 1,mid + 1,r,max(ul,mid + 1),ur,q);
  }
  void add(edge_query q,int l,int r){addTree(1,0,size - 1,l,r,q);}
  void dfs(int v,int l,int r,vector<int> &ans){
    // change in data structure
    for(edge_query &q: tree[v]) q.status = uf.unionSet(q.v,q.u);
    if(l == r) ans[l] = uf.comps;
    else{
      int mid = (l + r)/2;
      dfs(2*v,l,mid,ans);
      dfs(2*v + 1,mid + 1,r,ans);
    }
    // rollback in data structure
    for(edge_query q: tree[v]) if(q.status) uf.rb();
  }
  vector<int> getAns(){
    vector<int> ans(size);
    dfs(1,0,size - 1,ans);
    return ans;
  }
};