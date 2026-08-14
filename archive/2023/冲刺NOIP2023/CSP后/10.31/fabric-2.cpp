#include <bits/stdc++.h>
#define db if(0)
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("fabric.in","r",stdin);
	freopen("fabric.out","w",stdout);
}
const int N=2050;
int a[N][N],f[N][N];
int n,m,k;
struct dsu{
	int f[N],siz[N],L[N],R[N];
	void init() {
		for(int i=1;i<=m;i++) f[i]=i,siz[i]=1,L[i]=i,R[i]=i;
	}
	int find(int x) {
		if(f[x]==x) return x;
		int root=find(f[x]);
		L[root]=min(L[x],L[root]);
		R[root]=max(R[root],R[x]);
		return f[x]=root;
	}
	void merge(int x,int y){
		int u=find(x),v=find(y);
		if(u==v) return ;
		if(siz[u]<siz[v]) swap(u,v);
		f[v]=u;
		siz[u]+=siz[v];
		L[u]=min(L[u],L[v]);
		R[u]=max(R[u],R[v]);
		return ;
	}
}d;
vector<int>v[N][N];
int calc(int w,int h){
	int minn=((k+h-1)/h);
	if(minn>w) return 0; 
	int ans=0;
	ans+=(1+1+w-minn)*(w-minn+1)/2;
	return ans;
}
int tag[N];
int c[N][N],sumc[N][N];
signed main(){
	fil();
	n=read(),m=read(),k=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			a[i][j]=read();
		}
	}
	for(int i=n;i>=1;i--) {
		for(int j=1;j<=m;j++) {
			if(a[i][j]==0) f[i][j]=f[i+1][j]+1;
			else f[i][j]=0;
			v[i][f[i][j]].push_back(j);
		}
	}
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			c[i][j]=calc(j,i);
			sumc[i][j]=sumc[i-1][j]+c[i][j];
		}
	}
	int ans=0;
	for(int i=1;i<=n;i++) {
		d.init();
		for(int j=1;j<=m;j++) tag[j]=0;
		for(int j=n;j>=1;j--) {
			for(int h=0;h<v[i][j].size();h++) {
				int y=v[i][j][h];
				tag[y]=1;
			}
			for(int h=0;h<v[i][j].size();h++) {
				int y=v[i][j][h];
				if(tag[y-1]) {
					d.merge(y,y-1);
				}
				if(tag[y+1]) {
					d.merge(y,y+1);
				}
				if(h!=0) {
					int pre=v[i][j][h-1];
					int x=d.find(pre);
					if(x!=d.find(y)) {
						int w=d.R[x]-d.L[x]+1;
						ans+=(sumc[j][w]-sumc[max(f[i][d.L[x]-1],f[i][d.R[x]+1])][w]);
					}
				}
			}
			if(v[i][j].size()>=1) {
				int x=d.find(v[i][j][v[i][j].size()-1]);
				int w=d.R[x]-d.L[x]+1;
				ans+=(sumc[j][w]-sumc[max(f[i][d.L[x]-1],f[i][d.R[x]+1])][w]);
			}
		} 
	} 
	cout<<ans;
	return 0;
}
