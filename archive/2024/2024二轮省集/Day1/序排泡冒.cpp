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
const int N=5e5+505,mod=998244353;
int p[N];
vector<int>s[N]; 
int ksm(int a,int b) {
	if(b==1) return a;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod;
}
struct seg{
	struct tree{
		int ls,rs,val;
		int tag;//try per-m tag
	}t[N*32];
	#define ls(x) (t[x].ls)
	#define rs(x) (t[x].rs)
	#define mid (l+r>>1)
	void modify(int &p,int pre,int l,int r,int x,int k) {
		p=++cnt;
		t[p]=t[pre];
	}
	void update(int &p,int pre,int l,int r,int nl,int nr,int k) {
		p=++cnt;
		if(nl<=l&&r<=nr) {
			t[p].tag+=k;return ;
		}
		if(nl<=mid) update(ls(p),ls(pre),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),rs(pre),mid+1,r,nl,nr,k);
		return ;
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nl<=l&&r<=nr) {
			return t[p];
		}
		int ans=0;
		if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
		if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
		return ans;
	}
	
}t;

void dfs(int x,int fa) {
	/**/
	t.update(rt[x],1,n,dep[f[x][0]]+1,dep[x]-1,1);
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
	}
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs(y,x);
		tmp=i;
	}
}
int main(){
	//fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		p[i]=read();
	}
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
	}
	dfs(1,0);
	for(int i=1;i<=n;i++) {
		if(a[i]) 
	}
	return 0;
}
