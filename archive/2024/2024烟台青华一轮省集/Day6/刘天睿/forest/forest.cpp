#include <bits/stdc++.h>
#define ll long long
#define int ll
#define pii pair<ll,ll>
#include <set>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("forest3.in","r",stdin);
	freopen("forest.out","w",stdout);
}
const int N=2e5+505;
struct edge{
	int u,v;
	ll w;
}e1[N],e2[N],ea[N],eb[N];
bool cmp(edge a,edge b) {
	return a.w<b.w;
}
int n;
multiset<int>s[N]; 
struct dsu{
	int f[N],siz[N];
	void init() {
		for(int i=1;i<=n;i++) f[i]=i,siz[i]=1;
	}
	int find(int x) {
		if(f[x]==x) return x;
		return f[x]=find(f[x]);
	}
	void merge(int x,int y) {
		if(siz[x]<siz[y]) swap(x,y);
		siz[x]+=siz[y],f[y]=x;
	}
}d1,d2;
int s1[N];
int a,b,k;
void work1() {
	for(int i=1;i<=a;i++) {
		int u=read(),v=read(),w=read();e1[i]=edge{u,v,w};
	}
	for(int i=1;i<=b;i++) {
		int u=read(),v=read(),w=read();e2[i]=edge{u,v,w};
	}
	sort(e1+1,e1+1+a,cmp);sort(e2+1,e2+1+b,cmp);
	d1.init(),d2.init();
	int cnta=0,cntb=0;
	for(int i=1;i<=a;i++) {
		int u=d1.find(e1[i].u),v=d1.find(e1[i].v),w=e1[i].w;
		if(u==v) continue;
		ea[++cnta]=e1[i];
		d1.merge(u,v);
	}
	for(int i=1;i<=b;i++) {
		int u=d2.find(e2[i].u),v=d2.find(e2[i].v),w=e2[i].w;
		if(u==v) continue;
		eb[++cntb]=e2[i];
		d2.merge(u,v);
	}
	d1.init(),d2.init();
	ll sum1=0,sum2=0,ans=1e18+7;
	for(int i=0;i<=cnta;i++) {
		if(i!=0) {
			s1[ea[i].u]=1,s1[ea[i].v]=1;
			int u=d1.find(ea[i].u),v=d1.find(ea[i].v);
			sum1+=1ll*d1.siz[u]*d1.siz[v];
			d1.merge(u,v);
			sum2=sum1;
			d2.init();
			for(int j=1;j<=n;j++) s[j].clear();
		}	
		for(int j=1;j<=n;j++) if(s1[j]) s[j].insert(d1.find(j)); else s[j].insert(0);
		for(int j=0;j<=cntb;j++) {
			int u=d2.find(eb[j].u),v=d2.find(eb[j].v);	
			if(s[u].size()>s[v].size()) swap(u,v);
			vector<int>vec;
			for(int x:s[u]) {
				if(x==0) sum2+=1ll*s[v].size();
				else sum2+=1ll*(s[v].size()-s[v].count(x));
				vec.push_back(x);
			}
			for(int x:vec) s[v].insert(x);
			d2.f[u]=v;
			d2.siz[v]+=d2.siz[u];
			if(sum2>=k) {
				ans=min(ans,1ll*ea[i].w+1ll*eb[j].w);
				break;
			}
		}
	}
	if(ans>=1e18) cout<<-1; 
	else cout<<ans<<endl;
}
pii da[N];
void work2() {
	for(int i=1;i<=a;i++) {
		int u=read(),v=read(),w=read();e1[i]=edge{u,v,w};
	}
	for(int i=1;i<=b;i++) {
		int u=read(),v=read(),w=read();e2[i]=edge{u,v,w};
	}
	sort(e1+1,e1+1+a,cmp);sort(e2+1,e2+1+b,cmp);
	d1.init(),d2.init();
	int cnta=0,cntb=0;
	ll res=0;
	for(int i=1;i<=a;i++) {
		int u=d1.find(e1[i].u),v=d1.find(e1[i].v),w=e1[i].w;
		if(u==v) continue;
		res+=1ll*d1.siz[u]*d1.siz[v];
		da[++cnta]=pii(res,w);
		d1.merge(u,v);
	}
	int ind=cnta;
	res=0;
	ll ans=1e18+7;
	for(int i=0;i<=b;i++) {
		if(i==0) {
			while(da[ind].fi+res>=k) {
				ans=min(ans,da[ind].se);
				ind--;
				if(ind==-1) break;
			}
		} 
		int u=d2.find(e2[i].u),v=d2.find(e2[i].v);
		ll w=e2[i].w;
		if(u==v) continue;
		res+=1ll*d2.siz[u]*d2.siz[v];
		while(da[ind].fi+res>=k) {
			ans=min(ans,da[ind].se+w);
			ind--;
			if(ind==-1) break;
		}
		d2.merge(u,v);
	}
	if(ans>=1e18) cout<<-1; 
	else cout<<ans<<endl;
	d1.init(),d2.init();
}
signed main() {
//	fil();
	n=read(),a=read(),b=read(),k=read();
	if(n<=2000000||a<=10) work1();
	else work2();
	return 0;
}
/*
200000 0 3 3
135712 118584 670867088
72546 31680 1279343
123412 184392 678367510
*/ 

