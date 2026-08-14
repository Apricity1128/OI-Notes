#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=2e5+50;
int a[N];
vector<int>s[N];
struct tree{
	int ls,rs,v;
}t[N*50];
int cnt;
#define ls(x) (t[x].ls)
#define rs(x) (t[x].rs)
#define mid ((l+r)>>1)
inline void push_up(int p) {
	t[p].v=min(t[ls(p)].v==0?1e9:t[ls(p)].v,t[rs(p)].v==0?1e9:t[rs(p)].v);
}
void update(int pre,int &p,int l,int r,int x,int k) {
	if(!p) p=++cnt,t[p].v=t[pre].v;	
	if(t[p].v) {
		t[p].v=min(t[p].v,k);
	}else t[p].v=k;
	if(l==r) {
		return ;
	}
	if(x<=mid) t[p].rs=t[pre].rs,update(ls(pre),ls(p),l,mid,x,k);
	else ls(p)=ls(pre),update(rs(pre),rs(p),mid+1,r,x,k);
//	push_up(p);
}
int query(int p,int l,int r,int nl,int nr) {
//	cout<<t[p].v<<endl;
	if(nl<=l&&r<=nr) {
		return t[p].v;
	} 
	int ans=1e9,tmp=0;
	if(nl<=mid) {
		tmp=query(ls(p),l,mid,nl,nr);
		if(tmp>0) ans=min(ans,tmp);
	} 
	if(mid<nr) {
		tmp=0;
		tmp=query(rs(p),mid+1,r,nl,nr);
		if(tmp>0) ans=min(ans,tmp);
	}
	return ans;
}
int tot;
int rt[N];
int siz[N],dfn[N],dep[N];
vector<int>vec[N];
void dfs(int x,int fa) {
	siz[x]=1;
	dfn[x]=++tot;
	dep[x]=dep[fa]+1; 
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
		siz[x]+=siz[y];
	}
}
int db[N];
int main(){
//	fil();
//	t[0].v=1e9;
	int n=read(),r=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
	}
	for(int i=1;i<n;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
	}
	dfs(r,0);
	for(int i=1;i<=n;i++) {
		vec[dep[i]].push_back(i);
	}
	int maxdep=0,ls=0;
	for(int i=1;i<=n;i++) {
		for(int x:vec[i]) {
//			cout<<a[x]<<endl;
//			cout<<x<<" "<<ls<<endl;
			update(rt[ls],rt[x],1,n,dfn[x],a[x]);
			maxdep=max(maxdep,i);
			db[i]=x;
			ls=x;
		}
//		cout<<i<<": ";
//		for(int j=1;j<=n;j++) cout<<query(rt[i],1,n,j,j)<<" ";
//		cout<<endl;
	}
//		for(int i=1;i<=n;i++) {
////		for(int x:vec[i]) {
//////			cout<<a[x]<<endl;
////			update(rt[i-1],rt[i],1,n,dfn[x],a[x]);
////			maxdep=max(maxdep,i);
////		}
//		cout<<i<<": ";
//		for(int j=1;j<=n;j++) cout<<query(rt[i],1,n,j,j)<<" ";
//		cout<<endl;
//	}
	int m=read();
	int lans=0;
	while(m--) {
		int x=read(),k=read();
		x=(x+lans)%n+1;k=(k+lans)%n;
//		cout<<"real:"<<x<<" "<<k<<endl;
//		cout<<min(maxdep,dep[x]+k)<<" "<<dfn[x]<<" "<<dfn[x]+siz[x]-1<<endl;
		lans=query(rt[db[min(maxdep,dep[x]+k)]],1,n,dfn[x],dfn[x]+siz[x]-1); 
		cout<<lans<<"\n";
	}
	return 0;
}

