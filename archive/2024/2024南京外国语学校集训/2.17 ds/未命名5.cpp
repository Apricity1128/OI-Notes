#include<bits/stdc++.h>
using namespace std;
#define rep(i,j,k) for(int i=(j);i<=(k);i++)
#define per(i,j,k) for(int i=(j);i>=(k);i--)
#define eb emplace_back
#define mkp make_pair
#define fi first
#define se second
#define ll long long
#define ull unsigned long long
#define db double
#define ldb long double
#define pii pair<int,int>
#define SZ(a) ((int)(a).size())
#define ALL(a) (a).begin(),(a).end()
#define mem(a,b) memset(a,b,sizeof(a))
#define IOS ios::sync_with_stdio(false),cin.tie(0)
#define int long long
const int N=200010;
const int base=13331;
const int mod=9214373;
int n,m,q,ans[N],t[N*31],rt[N],mi[N],ls[N*31],rs[N*31],idx[N],tot;
vector<pair<int,int>> e[N];
struct Edge{
  int u,v,w,vis;
}edge[N];
#define mid ((l+r)>>1)
void upd(int &p,int q,int l,int r,int x){
  p=++tot,t[p]=t[q],ls[p]=ls[q],rs[p]=rs[q];
  if(l==r) return t[p]=1,void();
  if(x<=mid) upd(ls[p],ls[q],l,mid,x);
  else upd(rs[p],rs[q],mid+1,r,x);
  t[p]=(t[ls[p]]*mi[r-mid]%mod+t[rs[p]])%mod;
}
bool compare(int x,int y,int l,int r){
  if(!x||!y) return y?1:0;
  if(l==r) return t[x]<t[y];
  if(t[ls[x]]!=t[ls[y]]) return compare(ls[x],ls[y],l,mid);
  return compare(rs[x],rs[y],mid+1,r);
}
bool rcompare(int x,int y,int l,int r){
  if(!x||!y) return !x?0:1;
  if(l==r) return t[x]<t[y];
  if(t[ls[x]]!=t[ls[y]]) return rcompare(ls[x],ls[y],l,mid);
  return rcompare(rs[x],rs[y],mid+1,r);
}
void solve(int c,int l,int r){
  if(!c) return;
  if(l==r) {
  	ans[idx[l]]=t[c];
  	cout<<idx[l]<<" "<<t[c]<<endl;
  }
  solve(ls[c],l,mid),solve(rs[c],mid+1,r);
}
struct node{
  int u,rt;
  node(){}
  node(int x,int y){u=x,rt=y;}
  friend bool operator>(node x,node y){
    return compare(x.rt,y.rt,1,m);
  }
  friend bool operator<(node x,node y){
    return rcompare(x.rt,y.rt,1,m);
  }
};
priority_queue<node> pq;
signed main(){IOS;
  cin>>n>>m>>q;
  rep(i,1,m) cin>>edge[i].u>>edge[i].v;
  int tim=0;
  rep(i,1,q){
    int x; cin>>x;
    if(!edge[x].vis) edge[x].vis=1,edge[x].w=++tim,idx[tim]=i;
    else ans[i]=1;
  }
  rep(i,1,m) if(!edge[i].vis) edge[i].w=++tim;
  rep(i,1,m){
    Edge cur=edge[i];
    e[cur.u].eb(cur.v,cur.w);
  }
  mi[0]=1; rep(i,1,m) mi[i]=mi[i-1]*base%mod;
  rt[1]=tot=1,pq.push(node(1,1));
  while(!pq.empty()){
    int u=pq.top().u,nrt=pq.top().rt;
    pq.pop();
    if(rt[u]!=nrt) continue;
    for(auto nxt:e[u]){
      int v=nxt.fi,w=nxt.se,tmp;
      // cerr<<u<<"->"<<v<<": "<<w<<"\n";
      upd(tmp,nrt,1,m,w);
      if(!rt[v]||compare(tmp,rt[v],1,m)){
        rt[v]=tmp,pq.push(node(v,tmp));
      }
    }
  }
  solve(rt[n],1,m);
  rep(i,1,q) cout<<1-ans[i]<<"\n";
}
