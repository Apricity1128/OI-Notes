#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int n;
void fil(){
	freopen("lcc.in","r",stdin);
//	freopen("lcc.out","w",stdout);
}
const int N=1e6+555;
vector<int>s[N];
int g1,g2,siz[N],tag[N],t[N],f[N];
void dfs(int x,int fa) {
	f[x]=fa;
	siz[x]=1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];if(y==fa) continue;
		dfs(y,x);
		siz[x]+=siz[y];
		tag[x]+=tag[y];
	}
	if(siz[x]==n/2) {
		tag[x]=1;
		g1=x;
		g2=fa;
	}
}
int _f[N][21],V[N];
int ans[N],sum[N];
#define pii pair<int,int>
vector<pii>Tag[N];
void solve1(int x,int fa) {
	int v=1;
	int xx=x,wxx=x;
	for(int i=20;i>=0;i--) {
		if(!_f[xx][i]) continue;
		if(siz[_f[xx][i]]<n/2+siz[x]) {
			xx=_f[xx][i];
		} else if(siz[_f[xx][i]]==n/2+siz[x]){
			v=_f[xx][i];
			break;
		}
	}
	int u=0;
	for(int i=20;i>=0;i--) {
		if(!_f[wxx][i]) continue;
		if(siz[_f[wxx][i]]<n/2-siz[x]) {
			wxx=_f[wxx][i];
		} else if(siz[_f[wxx][i]]==n/2-siz[x]){
			u=_f[wxx][i];
			break;
		}
	}
	ans[x]+=siz[u];
//	if(siz[v]!=n) cout<<siz[v]-siz[x]<<endl;
	V[x]=v;
	if((n/2-siz[x])>0) Tag[v].push_back(pii(-1*(n/2-siz[x]),x));
	if((n/2-siz[x])>0) Tag[x].push_back(pii(1*(n/2-siz[x]),x));
	for(int y:s[x]) {
		if(y==fa) continue;
		solve1(y,x);
	}
}
namespace seg{
	struct tree{
		int ls,rs,val;
	}t[N*45];
	#define ls(x) (t[x].ls)
	#define rs(x) (t[x].rs)
	#define mid (l+r>>1)
	inline void push_up(int p) {
		t[p].val=t[ls(p)].val+t[rs(p)].val;
	}
	int cnt;
	void update(int &p,int l,int r,int x,int k) {
		p=++cnt;
		if(l==r) {
			t[p].val++;
			return ;
		}
		if(x<=mid) update(ls(p),l,mid,x,k);
		else update(rs(p),mid+1,r,x,k);
		push_up(p);
		return ;
	}
	int merge(int p,int q,int l,int r) {
		if(!p||!q) return p+q;
//		t[p].val+=t[q].val;
		if(l==r) {
			t[p].val+=t[q].val;
			return p;
		}
		t[p].ls=merge(ls(p),ls(q),l,mid);
		t[p].rs=merge(rs(p),rs(q),mid+1,r);
//		push_up(p);
		return p;
	}
	int query(int p,int l,int r,int x) {
		if(l==r) return t[p].val;
		if(x<=mid) return query(ls(p),l,mid,x);
		else return query(rs(p),mid+1,r,x); 
	}
}
using namespace seg;
int rt[N];
void solve2(int x,int fa) {
	update(rt[x],1,n,siz[x],1);
	for(int y:s[x]) {
		if(y==fa) continue;
		solve2(y,x);
		merge(rt[x],rt[y],1,n);
	}
	for(pii y:Tag[x]) {
		if(y.first<0) {
			ans[y.second] -= query(rt[x],1,n,-y.first)*(-y.first);
		}else{
			ans[y.second] += query(rt[x],1,n,y.first)*y.first;
		}
	}
	if(siz[x]-n/2>0) sum[x]=query(rt[x],1,n,siz[x]-n/2)*(siz[x]-n/2);
}
int res;
void solve3(int x,int fa) {
//	cout<<x<<":"<<(siz[V[x]]-siz[x]+ans[x])<<endl;
	res+=(siz[x]-sum[x])*(siz[V[x]]-siz[x]+ans[x]);
	for(int y:s[x]) {
		if(y!=fa) solve3(y,x);
	}
}
void solve4(int x,int fa) {
	siz[x]=1;
	for(int y:s[x]) {
		if(y==fa) continue;
		solve4(y,x);
		siz[x]+=siz[y];
	}
//	cout<<x<<" "<<siz[x]<<endl;
	if(siz[x]!=n/2) res+=(siz[x]-sum[x])*(n/2);
}
signed main(){
	fil();
	n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
	}
	dfs(1,0);

	for(int i=1;i<=n;i++) _f[i][0]=f[i];
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=20;j++)
		_f[i][j]=_f[_f[i][j-1]][j-1];
	}
	solve1(1,0);
	solve2(1,0);
	if(tag[1]) {
//		return 0;
		memset(siz,0,sizeof siz);
		solve4(g1,g2);
		solve4(g2,g1);
		return 0;
	}
	solve3(1,0);
	cout<<res<<endl;
	return 0;
}
