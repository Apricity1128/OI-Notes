#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("mst.in","r",stdin);
	freopen("mst.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
struct edge{
	int u,v,a,b,w;
}e[1000];
edge ed[1000];
int f[1000];
bool cmp(edge a,edge b) {
	return a.w<b.w;
}
int find(int x) {
	if(f[x]==x) return x;
	return f[x]=find(f[x]);
}
int n,m;
int kru() {
	int sum=0;
	sort(e+1,e+1+m,cmp);
	for(int i=1;i<=n;i++) f[i]=i;
	int x=0;
	for(int i=1;i<=m;i++) {
		int u=e[i].u,v=e[i].v;
		int a=find(u),b=find(v);
		if(a==b) continue;
		f[a]=b;
		sum+=e[i].w;
	}
	return sum;
}
int ans[10000];
signed main() {
//	fil();
	n=read(),m=read();
	if(m>20) return 0;
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),a=read(),b=read();
		e[i]=edge{u,v,a,b,0};
	}
	memset(ans,0,sizeof ans);
	for(int i=0;i<(1<<m);i++) {
		int cnta=0;
		for(int j=1;j<=m;j++) {
			if((i&(1<<(j-1)))) {
				e[j].w=e[j].a;
				cnta++;
			}else{
				e[j].w=e[j].b;
			}
		}
//		cout<<cnta<<endl; 
		ans[cnta]=max(ans[cnta],kru());//kru();
	}
	for(int i=0;i<=m;i++) {
		cout<<ans[i]<<"\n";
	}
	return 0;
}

