#include <bits/stdc++.h>
#define int long long
#define db if(0)
using namespace std;
int read() {
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=h*10+c-48,c=getchar();
	return h;
}
int c,T;

const int N=2e5+505;
const int inf=1e15+7;
struct node{
	int l,r,v;
}s[N];
bool cmp(node a,node b) {
	if(a.r==b.r) {
		return a.l<b.l;
	}
	return a.r<b.r;
}
struct SEG{
	int tree[N*4],tag[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid ((l+r)>>1)
	void build(int p,int l,int r) {
		tree[p]=0;
		tag[p]=0;
		if(l==r) {
			return ;
		}
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
	}
	void push_up(int p) {
		tree[p]=max(tree[ls(p)],tree[rs(p)]);
		return ;
	}
	void push_down(int p,int l,int r) {
		if(!tag[p]) return ;
		tree[ls(p)]+=tag[p],tree[rs(p)]+=tag[p];
		tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];
		tag[p]=0;
		return ;
	}
	void update(int p,int l,int r,int nl,int nr,int k){
		if(nl<=l&&r<=nr) {
			tree[p]+=k;
			tag[p]+=k;
			return ;
		}
		push_down(p,l,r);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nl<=l&&r<=nr) {
			return tree[p];
		}
		push_down(p,l,r);
		int ans=-inf;
		if(nl<=mid) ans=max(ans,query(ls(p),l,mid,nl,nr));
		if(mid<nr) ans=max(ans,query(rs(p),mid+1,r,nl,nr));
		return ans;
	}
}t;
int n,m,k,d;
void print(int l,int r) {
	for(int j=l;j<=r;j++) {
		cout<<t.query(1,1,n,j,j)<<" ";
	}
	cout<<endl;
	return ;
}
int dp[N];
void solve() {
db	cout<<d<<endl;
	t.build(1,1,n);
	int idx=1,dp0=0,dpp=0;
	for(int i=1;i<=n;i++) {
		int L=max(1ll,i-k+1);
db		cout<<L<<endl;
//		dp0=max(dp0,t.query(1,1,n,max(L-1,1ll),i));
		if(i>=2) t.update(1,1,n,i,i,dp[i-2]);
		t.update(1,1,n,L,i,-d);
		while(idx<=m) {
db			cout<<s[idx].l<<" "<<s[idx].r<<" "<<s[idx].v<<endl;
			if(s[idx].r>i) break;
			if(L<=s[idx].l) t.update(1,1,n,L,s[idx].l,s[idx].v);
			else return ;
			idx++;
		}
		
		dp[i]=max(dp[i-1],t.query(1,1,n,L,i));
db		print(L,i);
	}
	int L=max(1ll,n-k+1);
	int ans=t.query(1,1,n,L,n);
	printf("%lld\n",max(ans,dp[n-1]));
	return ;
}
void fil() {
	freopen("run3.in","r",stdin);
	freopen("run.out","w",stdout);
}
signed main(){
//	fil();
	c=read(),T=read();
	while(T--) {
		memset(dp,0,sizeof dp);
		memset(s,0,sizeof s);
//		if(T==9) continue;
//		cout<<T<<": ";
		n=read(),m=read(),k=read(),d=read();
//		k--;
		for(int i=1;i<=m;i++) {
			int x=read(),y=read(),v=read();
			s[i]=node{x-y+1,x,v};
		}
		sort(s+1,s+1+m,cmp);
		solve();
	}
	return 0;
}
