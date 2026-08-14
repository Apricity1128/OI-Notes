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
	freopen("plan.in","r",stdin);
	freopen("plan.out","w",stdout);
}
const int N=5e5+500;
pii e[N];
int cf[N],b[N];
int n,tot;
namespace sub1{
	void work() {
		memset(cf,0,sizeof cf);
		for(int i=1;i<=n;i++) {
			cf[e[i].fi]++,cf[e[i].se+1]--;
		}
		int x=0,ans=0;
		for(int i=1;i<=tot;i++) {
			x+=cf[i];ans=max(ans,x);
		} 
		cout<<ans-1<<'\n';
	}
} 
namespace sub2{
	struct tree{
		#define ls(x) (x<<1)
		#define rs(x) (x<<1|1)
		#define mid ((l+r)>>1)
		int t[N*4];
		void push_up(int p) {
			t[p]=min(t[ls(p)],t[rs(p)]);
		} 
		int qry(int p,int l,int r,int nl,int nr) {
			if(nl<=l&&r<=nr) {
				return t[p];
			}
			int ans=1e9;if(nl<=mid) ans=min(ans,qry(ls(p),l,mid,nl,nr));
			if(mid<nr) ans=min(ans,qry(rs(p),mid+1,r,nl,nr));
			return ans; 
		}
		void upd(int p,int l,int r,int x,int k) {
			if(l==r) {
				return t[p]=min(t[p],k),void();
			}
			if(x<=mid) upd(ls(p),l,mid,x,k);
			else upd(rs(p),mid+1,r,x,k);
			push_up(p);
		}
	}t;
	void work() {
		sort(e+1,e+1+n);int ans=0;
		memset(t.t,0x3f,sizeof t);
		for(int i=1;i<=n;i++) {
			t.upd(1,1,tot,e[i].se,i);
			ans=max(ans,i-t.qry(1,1,tot,e[i].se,tot));
		}
		cout<<(ans+1)/2<<"\n";
	}
}
void work() {
	n=read();tot=0;
	for(int i=1;i<=n;i++) {
		e[i].fi=read(),e[i].se=read();b[++tot]=e[i].se+1;
		b[++tot]=e[i].fi;b[++tot]=e[i].se;
	}	
	sort(b+1,b+1+tot);
	tot=unique(b+1,b+1+tot)-b-1;
	for(int i=1;i<=n;i++) {
		e[i].fi=lower_bound(b+1,b+1+tot,e[i].fi)-b;
		e[i].se=lower_bound(b+1,b+1+tot,e[i].se)-b;
	}
	sort(e+1,e+1+n);
	int tag=0;
	for(int i=1;i<n;i++) {
		if(e[i].se>e[i+1].se) {
			tag=1;
		}
	}	
	if(tag==0) sub1::work();
	else sub2::work();	
}
signed main(){
	fil();
	int T=read();while(T--) {
		work();
	}
	return 0;
}



