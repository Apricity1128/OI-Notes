#include <bits/stdc++.h>
#define ll long long
#define db if(0)
#define il inline
using namespace std;
ll read(){
	char c=getchar();ll h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("firework.in","r",stdin);
	freopen("firework.out","w",stdout);
}
const int N=6e5+500;
namespace heap{
	int cnt=0;
	struct heap{
		int ls,rs;
		ll val;
		int fa,dist;
	}t[N];
	#define ls(x) t[x].ls
	#define rs(x) t[x].rs
	int merge(int a,int b) {
		if(!a||!b) return a+b;
		if(t[a].val<t[b].val) swap(a,b);
		rs(a)=merge(rs(a),b);
		if(t[ls(a)].dist<t[rs(a)].dist) swap(ls(a),rs(a));
		t[a].dist=t[rs(a)].dist+1;
		return a;
	}
	void pop(int &x) {
		x=merge(ls(x),rs(x));
	}
	int new_node(ll k) {
		t[++cnt].val=k;return cnt;
	}
}
using namespace heap;
int rt[N],deg[N],f[N];
ll w[N];
signed main(){
	fil();
	int n=read(),m=read();
	ll ans=0;
	for(int i=2;i<=n+m;i++) {
		f[i]=read();
		w[i]=read();
		ans+=w[i];
		deg[f[i]]++;
	}	
	for(int i=n+m;i>1;i--) {
		ll L=0,R=0;
		if(i<=n) {
			for(int j=1;j<=deg[i]-1;j++) pop(rt[i]);
			R=t[rt[i]].val;pop(rt[i]);
			L=t[rt[i]].val;pop(rt[i]);	
		}
		rt[i]=merge(rt[i],merge(new_node(L+w[i]),new_node(R+w[i])));
		rt[f[i]]=merge(rt[f[i]],rt[i]);
	}
	for(int i=1;i<=deg[1];i++) pop(rt[1]);
	while(rt[1]) {
		ans-=t[rt[1]].val,pop(rt[1]);
	}
	cout<<ans<<endl;	
	return 0;
}

