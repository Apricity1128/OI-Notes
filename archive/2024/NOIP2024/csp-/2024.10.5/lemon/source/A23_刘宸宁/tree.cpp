#include<bits/stdc++.h>
#define INF 0x3f3f3f3f3f3f3f3f
#define inf 0x3f3f3f3f
#define fo(a,i,b) for(ll i=a;i<=b;++i)
#define Fo(a,i,b) for(ll i=a;i>=b;--i)
#define read(x) scanf("%lld",&x)
#define wr(x) printf("%lld",x)
#define pr printf("\n")
#define pp printf(" ")
#define pb push_back
#define pii pair<ll,ll>
//#pragma GCC optimize(2)
typedef long long ll;
using namespace std;
const ll N=5e5+10;

ll n,m,fa[N],vis[N],vis1[N];
vector<pii > g[N];
struct L{ll u,v,w;}l[N];
inline bool cmp(L x,L y){return x.w<y.w;}
inline ll Find(ll x){return fa[x]==x?x:fa[x]=Find(fa[x]);}
inline void Link(ll x,ll y){ll xx=Find(x),yy=Find(y);if(xx==yy) return;fa[xx]=yy;}
inline ll dfs(ll x,ll op){
	vis[x]=op;
	priority_queue<pii,vector<pii>,greater<pii > > pq;
	for(pii y:g[x]) if(vis[y.second]!=op) pq.push(y);
	ll opt=1;
	while(pq.size()){
		pii y=pq.top();pq.pop();
		if(vis[y.second]!=op){
			if(!vis1[y.first]){opt=0;return 0;}
			vis[y.second]=opt;opt=min(opt,dfs(y.second,op));
			if(!opt) return 0;
		}
	}
	return opt;
}
inline void solve(){
	read(n),read(m);
	fo(1,i,m) read(l[i].u),read(l[i].v),l[i].w=i,g[l[i].u].pb({l[i].w,l[i].v}),g[l[i].v].pb({l[i].w,l[i].u});
	fo(1,i,n) fa[i]=i;
	ll cnt=0;
	sort(l+1,l+1+m,cmp);
	fo(1,i,m){
		if(Find(l[i].u)==Find(l[i].v)) continue;
		cnt++;Link(l[i].u,l[i].v);vis1[l[i].w]=1;
		if(cnt==n-1) break;
	}
	fo(1,i,n){printf(dfs(i,i)?"1":"0");};pr;
	fo(0,i,max(n,m)+1) g[i].clear(),vis1[i]=vis[i]=fa[i]=0,l[i]={0,0,0};
}
int main(){
	freopen("tree1.in","r",stdin);
	freopen("tree.out","w",stdout);
	ll tt;read(tt);while(tt--){solve();} 
	return 0;
}
/*
3 2 50
60 100 70
*/
