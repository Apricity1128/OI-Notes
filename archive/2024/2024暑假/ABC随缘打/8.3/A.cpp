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
	freopen("data.out","w",stdout);
}
const int N=3e5+500;
int a[N],n,m;
int check(int x) {
	int res=0;
	for(int i=1;i<=n;i++) {
		res+=min(x,a[i]);
	}
	return res<=m;
}
int s[N][32],cnt1[33];
struct seg{
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1)
	int tmax[N*4],tmin[N*4];
	void update(int p,int l,int r,int x,int k) {
		if(l==r) {
			tmin[p]=tmax[p]=k;return ;
		}
		if(x<=mid) update(ls(p),l,mid,x,k);
		else update(rs(p),mid+1,r,x,k);
		tmax[p]=max(tmax[ls(p)],tmax[rs(p)]) ;
		tmin[p]=min(tmin[ls(p)],tmin[rs(p)]);
	}
	int query(int p,int l,int r,int nl,int nr,int typ) {
		if(nl<=l&&r<=nr) {
			if(typ==1)	return tmax[p];
			else return tmin[p];
		}
		int ans;
		if(typ==1) ans=-1;
		else ans=1e10;
		if(typ==1) {
			if(nl<=mid) ans=max(ans,query(ls(p),l,mid,nl,nr,typ));
			if(mid<nr) ans=max(ans,query(rs(p),mid+1,r,nl,nr,typ));
		}
		else{
			if(nl<=mid) ans=min(ans,query(ls(p),l,mid,nl,nr,typ));
			if(mid<nr) ans=min(ans,query(rs(p),mid+1,r,nl,nr,typ));
		}
	}
}t1,t0;
void work() {
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) {
		l[i]=read(),r[i]=read();
		t1.update(1,1,n,i,l[i]);t0.update(1,1,n,i,r[i]);
		f[i][0]=min(f[i-1][0]+())
	}
	int q=read();
	for(int i=1;i<=q;i++) {
		int sx=read(),sy=read();
		int l=sx,r=n,res;
		while(l<=r) {
			if(check(mid)) {
				l=mid+1;
				res=mid;
			}else{
				r=mid-1;
			}
		}
		
	}
	return ;
} 
signed main(){
	//fil();
	int T=1;
	while(T--) work();
	return 0;
}
