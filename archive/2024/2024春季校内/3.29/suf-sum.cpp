#include <bits/stdc++.h>
#define ll long long
#define db if(0)
#define il inline
#define pii pair<int,int>
using namespace std;
const int inf=1e18+100;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
//	freopen("data.out","w",stdout);
}
const int N=2e5+5,M=1e6+10; 
struct line{
	ll k,b;
}l[N];
inline ll calc(ll id,ll x) {
	return x*l[id].k+l[id].b;
}
int rt;
vector<int>vec;
struct seg{
	int t[M*8];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1)
	void update(int p,int l,int r,int u) {
		int &v=t[p];
		if(calc(v,mid)<calc(u,mid)) swap(u,v),vec.push_back(p);
		if(calc(v,l)<calc(u,l)) update(ls(p),l,mid,u);
		if(calc(v,r)<calc(u,r)) update(rs(p),mid+1,r,u);
	}
	ll query(int p,int l,int r,int x) {
		if(l==r) {
			return calc(t[p],mid);
		}
		ll ans=calc(t[p],x);
		if(x<=mid) ans=max(ans,query(ls(p),l,mid,x));
		else ans=max(ans,query(rs(p),mid+1,r,x));
		return ans;
	}
	void build(int p,int l,int r) {
		t[p]=0;
		if(t[ls(p)]) build(ls(p),l,mid);
		if(t[rs(p)]) build(rs(p),mid+1,r);
	}
}t;
int siz[N],maxx[N],vis[N],v[N];
vector<int>s[N];
void calcsiz(int x,int fa,int tot) {
	siz[x]=1,maxx[x]=0;
	for(int y:s[x]) {
		if(vis[y]||y==fa) continue;
		calcsiz(y,x,tot);
		siz[x]+=siz[y];
		maxx[x]=max(maxx[x],siz[y]);
	}
	maxx[x]=max(maxx[x],tot-siz[x]);
	if(maxx[x]<maxx[rt]) rt=x;
	return ;
} 
ll ans=0;
int n,cnt;
void calcdis(int x,int fa,ll len,ll sum,ll sufsum,ll sufsum2,ll vroot) {
	for(int y:s[x]) {
		if(y==fa||vis[y]) continue;
		calcdis(y,x,len+1,sum+v[y],sufsum+v[y]*(len+1),sufsum2+sum-vroot+v[y],vroot);		
	}
	if(s[x].size()==1) {
		ans=max(ans,t.query(1,1,n,len-1)+sufsum2);
		l[++cnt]=line{sum,sufsum};
	}
}
void dfz(int x,int fa,int tot) {
	vis[x]=1;
	int cnt_st=0;
	for(int y:vec) t.t[y]=0;
	vec.clear();
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa||vis[y]) continue;
		int st=cnt;
		calcdis(y,x,2,v[x]+v[y],v[x]+v[y]+v[y],v[y],v[x]);
		int ed=cnt;
		for(int j=st+1;j<=ed;j++) t.update(1,0,n,j);
	}
	ans=max(ans,t.query(1,0,n,0));
	cnt=0;
	for(int y:vec) t.t[y]=0;
	vec.clear();
	for(int i=s[x].size()-1;i>=0;i--) {
		int y=s[x][i];
		if(y==fa||vis[y]) continue;
		int st=cnt;
		calcdis(y,x,2,v[x]+v[y],v[x]+v[y]+v[y],v[y],v[x]);
		int ed=cnt;
		for(int j=st+1;j<=ed;j++) t.update(1,0,n,j);
	}
	ans=max(ans,t.query(1,0,n,0));
	cnt=0;
	for(int y:s[x]) {
		if(y==fa||vis[y]) continue;
		int t=siz[y]>=siz[x]?(tot-siz[x]):siz[x];
		rt=0;
		calcsiz(y,x,t);
		dfz(rt,-1,t);
	}
}
signed main(){
//	fil();
	n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
	}
	for(int i=1;i<=n;i++) v[i]=read();
	ans=5;
	maxx[0]=inf;
	calcsiz(1,0,n);
	dfz(rt,0,n);
	cout<<ans<<endl;
	return 0;
}

