#include <bits/stdc++.h>
#define ll long long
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
char c[10];
const int N=5e5+5;
int op[N];
int f[N];
struct dsu{
	int f[N],siz[N],num[N];
	void init(int n) {
		for(int i=1;i<=N-10;i++) siz[i]=1,f[i]=i;
	}
	int find(int x) {
		if(f[x]==x) return x;
		return f[x]=find(f[x]); 
	}
	void merge(int a,int b) {
		int u=find(a),v=find(b); 
		if(siz[u]<siz[v]) swap(u,v);
		f[v]=u;
		siz[u]+=siz[v];
	}
}d; 
int b[N];
pii a[N];
int cnt;
int main(){
	//fil();
	int n=read();
	int m=read();
	d.init(n);
	for(int i=1;i<=m;i++) {
		int l=read(),r=read();
		a[i]=pii(l-1,r);
		b[++cnt]=l-1,b[++cnt]=r;
		scanf("%s",c+1);
		if(c[1]=='e') {
			op[i]=0;
		} else {
			op[i]=1;
		}	 
	} 
	sort(b+1,b+1+cnt);int tot=unique(b+1,b+1+cnt)-b-1;
	for(int i=1;i<=m;i++) {
		int l=lower_bound(b+1,b+1+tot,a[i].fi)-b;
		int r=lower_bound(b+1,b+1+tot,a[i].se)-b;
		if(op[i]==0) {
			d.merge(l,r);
			d.merge(l+tot,r+tot);	
		}
		else{
			d.merge(l,r+tot);
			d.merge(l+tot,r);
		}
		for(int j=1;j<=tot;j++) {
			int u=d.find(j),v=d.find(j+tot);
			if(u==v) {
				return printf("%d\n",i-1),0;
			}
		}
	}
	cout<<m;
	return 0;
}

