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
const int N=5e5+500;
int ans=0;
int a[N],x[N],s[N],b[N],y[N],n,pos[N],vis[N];
struct dsu{
	int f[N],siz[N],val[N];
	void init() {
		ans=0;
		for(int i=1;i<=n;i++) f[i]=i,siz[i]=1,val[i]=y[i];
	}
	int find(int x) {
		if(f[x]==x) return x;
		return f[x]=find(f[x]);
	}
	void merge(int u,int v) {
		int x=find(u),y=find(v);
		if(x==y) return ;
		if(siz[x]>siz[y]) swap(x,y);
		f[x]=y;
		siz[y]+=siz[x];
		val[y]+=val[x];
		ans=max(ans,val[y]);
	}
}d;
signed main(){
//	fil();
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) x[i]=read(),s[i]=s[i-1]+x[i];
	for(int i=1;i<=n;i++) b[i]=read(),pos[b[i]]=i;
	for(int i=1;i<=n;i++) y[i]=read();
	int res=0;
	for(int i=1;i<=n;i++) {
		d.init();
		for(int j=1;j<=n;j++) vis[j]=0;
		for(int j=1;i<i;j++) {
			int t=pos[a[j]];vis[t]=1;
			if(vis[t-1]==1) d.merge(t-1,t);
			if(vis[t+1]==1) d.merge(t+1,t);
		}
		for(int j=n;j>=i;j--) {
			int t=pos[a[j]];vis[t]=1;
			if(vis[t-1]==1) d.merge(t-1,t);
			if(vis[t+1]==1) d.merge(t+1,t); 
			cout<<ans<<endl;
			res=max(res,ans+s[j-1]-s[i-1]);
		}
	}
	cout<<res<<endl;
	return 0;
}

