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
int n;
const int N=1e6+50;
int sa[N],rk[N],ork[N],buc[N],id[N],pid[N];
bool cmp(int x,int y,int w) {
	return ork[x]==ork[y]&&ork[x+w]==ork[y+w];
}
char s[N];
int ht[N];
void build() {
	int m=1<<7,p=0;
	for(int i=1;i<=n;i++) buc[rk[i]=s[i]]++;
	for(int i=1;i<=m;i++) buc[i]+=buc[i-1];
	for(int i=n;i;i--) sa[buc[s[i]]--]=i;
	for(int w=1;;w<<=1,m=p,p=0) {
		for(int i=n-w+1;i<=n;i++) id[++p]=i;
		for(int i=1;i<=n;i++) if(sa[i]>w) id[++p]=sa[i]-w;
		for(int i=1;i<=m;i++) buc[i]=0;
		for(int i=1;i<=n;i++) buc[pid[i]=rk[id[i]]]++;
		for(int i=1;i<=m;i++) buc[i]+=buc[i-1];
		for(int i=n;i;i--) sa[buc[pid[i]]--]=id[i];
		for(int i=1;i<=n;i++) ork[i]=rk[i];p=0;
		for(int i=1;i<=n;i++) rk[sa[i]]=cmp(sa[i-1],sa[i],w)?p:++p;
		if(p==n) break;
	} 
	for(int i=1,k=0;i<=n;i++) {
		if(k) k--;
		while(s[i+k]==s[sa[rk[i]-1]+k]) k++;
		ht[rk[i]]=k;
	}
}
int a[N];
namespace dsu{
	int f[N],maxx[N],siz[N],minn[N];
	void init() {
		for(int i=1;i<=n;i++) f[i]=i,siz[i]=1,maxx[i]=a[i],minn[i]=a[i];
	}
	int find(int x) {
		if(f[x]==x) return x;
		return f[x]=find(f[x]);
	}
};
using namespace dsu;
pii t[N];
bool cmp1(pii a,pii b) {
	return a.se>b.se; 
}
int ans[N],res[N];
signed main(){
	n=read();
	scanf("%s",s+1);
	build();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) {
		t[i]=pii(i,ht[i]);
	}
	sort(t+1,t+1+n,cmp1);
	memset(res,-0x3f,sizeof res); 
	init();
	
	for(int i=1;i<=n;i++) {
		int x=sa[t[i].fi],y=sa[t[i].fi-1],w=t[i].se;
		int u=find(x),v=find(y);
		if(u==v) continue;
		ans[w]+=siz[u]*siz[v];
		res[w]=max(res[w],maxx[u]*maxx[v]);
		res[w]=max(res[w],minn[u]*minn[v]);
		if(siz[u]<siz[v]) swap(u,v);
		f[v]=u;
		siz[u]+=siz[v];
		maxx[u]=max(maxx[u],maxx[v]);
		minn[u]=min(minn[u],minn[v]);
	}
	for(int i=n-1;i>0;i--) {
		ans[i-1]+=ans[i];
		res[i-1]=max(res[i-1],res[i]);
	}
	for(int i=0;i<n;i++) {
		if(ans[i]==0) puts("0 0");
		else printf("%lld %lld\n",ans[i],res[i]);
	}
	return 0;
}

