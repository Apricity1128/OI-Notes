#include <bits/stdc++.h>
#define int long long
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("gamble.in","r",stdin);
	freopen("gamble.out","w",stdout);
}
int n;
struct node{
	int a,v;
};
const int N=5e+5+505;
int t[2*N];
node c[2*N];
bool cmp(node a,node b){
	return a.a<b.a;
}
int sum[2*N];
namespace seg{
	#define db long long
int cmp(db x,db y) { //(x>y:1) (x<y:-1) (x==y:0)
	if(x-y>0) return 1;
	if(y-x>0) return -1;
	return 0;
}
int cnt;
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define mid ((l+r)>>1)
struct line{
	db k,b; 
}p[N*2];
db calc(int u,int x) {
	if(u==0) return -4e18;
	return p[u].k*t[x]+p[u].b;
}
void add(int k,int b) {
	cnt++;
	p[cnt].k=k,p[cnt].b=b;
}
#define pdi pair<int,int>
	int tree[N*8];
	void modify(int p,int l,int r,int u) { // u is on the hand
		int &v=tree[p];
		int bmid=cmp(calc(u,mid),calc(v,mid));
		if(bmid==1) swap(u,v);
		int bl=cmp(calc(u,l),calc(v,l)),br=cmp(calc(u,r),calc(v,r));
		if(bl==1) modify(ls(p),l,mid,u);
		if(br==1) modify(rs(p),mid+1,r,u);
	}
	void update(int p,int l,int r,int nl,int nr,int u) {
		if(nl<=l&&r<=nr) {
			modify(p,l,r,u);
			return ;
		}
		if(nl<=mid) update(ls(p),l,mid,nl,nr,u);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,u);
		return ;
	}
	pdi pmax(pdi a,pdi b) {
		int x=cmp(a.first,b.first);
		if(x==1||(x==0&&a.second<b.second)) return a;
		if(x==-1||(x==0&&a.second>b.second)) return b;
		if(x==0) {
			if(a.second<b.second) return a;
			else return b;
		}
	}
	pdi query(int p,int l,int r,int u) {
		if(l==r) return {calc(tree[p],u),tree[p]};
		if(u<=mid) {
			return pmax(query(ls(p),l,mid,u),{calc(tree[p],u),tree[p]});
		} else{
			return pmax(query(rs(p),mid+1,r,u),{calc(tree[p],u),tree[p]});
		}
	}
}
int va[2*N];
int _d1,max1,d1[N],d2[N];
void dfs1(int x,int fa) {
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa) continue;
		d[y]=d[x]+w;
		if(d[y]>max1) {
			max1=d[y];_d1=y;
		}
		dfs1(y,x);
	}
}
void dfs2(int x,int fa){
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa) continue;
		d2[y]=d2[x]+w;
		if(d2[y]>max2) {
			max2=d2[y],_d2=y;
		}
		dfs2(y,x);
	}
}
signed main(){
//	fil();
	n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
	}
	dfs1(1,0);
	dfs2(1,0);
	int cnt=0;
	c[++cnt]=node{1,0},t[cnt]=1,c[++cnt]=node{1,0},t[cnt]=1;
	int a,b,x;
	for(int i=1;i<=n;i++)  a=read(),b=read(),x=read(),t[++cnt]=a,c[cnt]=node{a,x},t[++cnt]=b,c[cnt]=node{b,x};
	sort(c+1,c+1+cnt,cmp);sort(t+1,t+1+cnt);
	int tot=unique(t+1,t+1+cnt)-t-1;
	for(int i=1;i<=cnt;i++) {
		c[i].a=lower_bound(t+1,t+1+tot,c[i].a)-t;
		va[c[i].a]+=c[i].v;
	}
	for(int i=1;i<=tot;i++) {
		sum[i]=sum[i-1]+va[i];
	}
	int ans=-4e18;
	for(int i=1;i<=tot;i++) {
		seg::add(-4ll*t[i],2ll*sum[i]);
		seg::update(1,1,tot,1,tot,seg::cnt);
	}
	for(int i=1;i<=tot;i++) {
		ans=max(ans,2*sum[i]-2*sum[tot]+seg::query(1,1,tot,i).first);
	}
	cout<<ans;
	return 0;
}
