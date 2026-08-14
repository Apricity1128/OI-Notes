#include <bits/stdc++.h>
#define int long long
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
//	freopen("data.out","w",stdout);
}
int n,m;
const int N=1e5+500;
int dp[N],a[N],s[N];
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define mid ((l+r)>>1)
int t[N*4],tag[N*4];
inline void push_up(int p) {
	t[p]=min(t[ls(p)],t[rs(p)]);
}
inline void push_down(int p) {
	tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];
	t[ls(p)]+=tag[p],t[rs(p)]+=tag[p];
	tag[p]=0;
	return ; 
}
void update(int p,int l,int r,int nl,int nr,int k) {
	if(nl<=l&&r<=nr) {
		t[p]+=k;tag[p]+=k;return ;
	}
	push_down(p);
	if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
	if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
	push_up(p);
	return ;
}
int query(int p,int l,int r,int nl,int nr) {
	if(nr<nl) return 1e18;
	if(nl<=l&&r<=nr) {
		return t[p];
	}
	push_down(p);
	int ans=1e18;
	if(nl<=mid) ans=min(ans,query(ls(p),l,mid,nl,nr));
	if(mid<nr) ans=min(ans,query(rs(p),mid+1,r,nl,nr));
	return ans;
}
int q[N],b[N];
signed main(){
//	fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		b[i]=read();a[i]=read();
		s[i]=s[i-1]+a[i];
	}
	int j=1;
	int head=1,tail=1;
	b[0]=1e9+1;
	q[1]=0;
	update(1,0,n,0,0,b[1]);
	for(int i=1;i<=n;i++) {
		while(j<=i&&s[i]-s[j-1]>m) {
			j++;
		}
		vector<pii>v;
		int las=i-1;
		while(head<=tail&&b[q[tail]]<b[i]) {
//			update(1,0,n,q[tail]-1,las-1,-a[q[tail]]+a[i]);
//			update(1,0,n,q[tail]-1,las-1,);
			v.push_back(pii(q[tail]-1,-b[q[tail]]+b[i]));
			las=q[tail]-1;
			tail--;
		}
		if(!v.empty()) sort(v.begin(),v.end());
		if(!v.empty()) update(1,0,n,q[tail],v[0].fi,v[0].se);
		for(int t=0;t<(int)v.size()-1;t++) {
			update(1,0,n,v[t].fi+1,v[t+1].fi,v[t+1].se);
		}
		q[++tail]=i;
		dp[i]=query(1,0,n,j-1,i-1);
		update(1,0,n,i,i,dp[i]+b[i+1]);
	}
	cout<<dp[n]<<endl;
	return 0;
}
/*
6 20
14 11 6 2 5 12 
*/

