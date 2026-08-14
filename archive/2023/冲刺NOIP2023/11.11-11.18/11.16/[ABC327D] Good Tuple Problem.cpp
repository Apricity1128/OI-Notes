#include<bits/stdc++.h>
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
}
const int N=2e5+100;
int a[N],b[N];
int n,m;
struct dsu{
	int f[N],siz[N];
	dsu () {
		for(int i=1;i<=2*n;i++) f[i]=i,siz[i]=1;
	}
	int find(int x){
		if(f[x]==x) return x;
		return f[x]=find(f[x]);
	}
	void merge(int x,int y){
		int u=find(x),v=find(y);
		if(u==v) return ;
		if(siz[u]>siz[v]) swap(u,v);
		f[u]=v;
		siz[v]+=siz[u];
		return ;
	}
};
int main() {
	//fil();
	n=read(),m=read();
	dsu d;
	for(int i=1;i<=m;i++) a[i]=read();
	for(int i=1;i<=m;i++) b[i]=read();
	for(int i=1;i<=m;i++) {
		d.merge(a[i],b[i]+n);
		d.merge(a[i]+n,b[i]);
	}
	for(int i=1;i<=n;i++) {
		if(d.find(i)==d.find(i+n)) {
			puts("No");
			return 0;
		}
	}
	puts("Yes");
	return 0;
}

