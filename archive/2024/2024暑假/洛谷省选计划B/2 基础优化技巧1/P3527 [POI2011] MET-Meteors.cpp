#include <bits/stdc++.h>
#define int __int128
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
	freopen("met72.in","r",stdin);
//	freopen("data.out","w",stdout);
}
int n,m,k;
const int N=3e5+500;
int o[N],ans[N],lim[N],sum[N];
struct fenwick{
	int t[N];
	#define lowbit(x) (x&-x)
	void upd(int x,int k) {
		while(x<=m) t[x]+=k,x+=lowbit(x);
	}
	int qry(int x) {
		int sum=0; while(x) sum+=t[x],x-=lowbit(x);
		return sum;
	}
	void update(int l,int r,int k) {
		upd(l,k);
		upd(r+1,-k);
	}
	void init() {
		for(int i=1;i<=m;i++) t[i]=0;
	}
}t;
struct opt{
	int l,r,k;
}op[N];
int trans[N];
vector<int>q[N];
int Query(int id) {
	int ans=0;
	for(int i:q[id]) {
		ans+=t.qry(i);
	}
	return ans;
}
void solve(int l,int r,vector<int>v) {
	int mid=l+r>>1;
	if(l==r) {
		for(int x:v) ans[x]=l;
		return ;
	}
	vector<int>v1,v2;
	for(int i=l;i<=mid;i++) {
		if(op[i].l<=op[i].r)
		t.update(op[i].l,op[i].r,op[i].k);
		else t.update(1,op[i].r,op[i].k),t.update(op[i].l,m,op[i].k); //
	}
	for(int x:v) {
		int tmp=Query(x);
		if(tmp<lim[x]) lim[x]-=tmp,v2.push_back(x);
		else v1.push_back(x);
	}
	for(int i=l;i<=mid;i++) {
		if(op[i].l<=op[i].r)
		t.update(op[i].l,op[i].r,-op[i].k);
		else t.update(1,op[i].r,-op[i].k),t.update(op[i].l,m,-op[i].k); //
	}
	solve(l,mid,v1);solve(mid+1,r,v2);
}
signed main(){
//	fil();
	n=read(),m=read();
	for(int i=1;i<=m;i++) q[read()].push_back(i);//o[i]=read(),trans[o[i]]=i;
	for(int i=1;i<=n;i++) lim[i]=read();
	int k=read();
	for(int i=1;i<=k;i++) {
		op[i].l=read(),op[i].r=read(),op[i].k=read();
	}
	vector<int>v;
	for(int i=1;i<=n;i++) v.push_back(i);
	solve(1,k+1,v);
	for(int i=1;i<=n;i++) {
		long long t=ans[i];
		if(ans[i]==k+1) puts("NIE");
		
		else printf("%lld\n",t);
	}
	return 0;
}
