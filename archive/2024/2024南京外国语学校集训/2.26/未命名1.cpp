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
void fil(){
	freopen("snow.in","r",stdin);
	freopen("snow.out","w",stdout);
}
int n,m;
const int N=1e6+5;
int a[N],b[N];
int t[N*4],tag[N*4];
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define mid (l+r>>1)
void pd(int p,int l,int r) {
	tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];
	t[ls(p)]+=tag[p]*(mid-l+1),t[rs(p)]+=tag[p]*(r-mid);
	tag[p]=0;
}
void upd(int p,int l,int r,int nl,int nr,int k) {
	if(nl<=l&&r<=nr) {
		t[p]+=k*(r-l+1);tag[p]+=k;return ;
	}
	pd(p,l,r);
	if(nl<=mid) upd(ls(p),l,mid,nl,nr,k);
	if(mid<nr) upd(rs(p),mid+1,r,nl,nr,k);
	t[p]=t[ls(p)]+t[rs(p)];
}
int qry(int p,int l,int r,int x) {
	if(l==r) return t[p];
	pd(p,l,r);
	if(x<=mid) return qry(ls(p),l,mid,x);
	else return qry(rs(p),mid+1,r,x);
}
namespace sub1{
	stack<int>sta;
	int ls[N];
	void solve() {
		sta.push(0);
		a[0]=1e9;
		for(int i=1;i<=n;i++) {
			while(!sta.empty()&&a[sta.top()]<=a[i]) {
				sta.pop();
			}
			ls[i]=sta.top();sta.push(i);
		}
		for(int i=1;i<=m;i++) {
			int op=read();
			if(op==1) {
				int l=read(),r=read(),k=read();
				upd(1,1,n,l,r,k);
//				for(int j=l;j<=r;j++) b[j]+=k;
			}else{
				int u=read(),v=read(),ans=0,las=v;
				if(v==u) {
					printf("%lld\n",qry(1,1,n,v));
					continue;
				}
				while(v>u) {
					ans+=qry(1,1,n,v);
					v=ls[v];
					if(v==u) {
						las=u;
						ans+=qry(1,1,n,u);
						break;
					}
				}
				if(las==u) printf("%lld\n",ans);
				else puts("-1");
			}
		}
	}
}
signed main(){
	fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	sub1::solve();
	return 0;
}

