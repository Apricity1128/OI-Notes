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
const int N=410;
int d[N][N];
struct node{
	int u,v,w;
}e[(int)2e5+100];
int f[(int)2e5+100][2];
signed main(){
//	fil();
	int n=read(),m=read();
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) d[i][j]=1e18;
	}
	for(int i=1;i<=n;i++) d[i][i]=0;
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		d[u][v]=d[v][u]=min(d[u][v],w);
		e[i]=node{u,v,w};
	}
	for(int k=1;k<=n;k++) {
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=n;j++) {
				if(i!=j)
				d[i][j]=min(d[i][j],d[i][k]+d[k][j]);
			}
		}
	}
	int q=read();
	for(int i=1;i<=q;i++) {
		int k=read();
		vector<int>p;
		for(int j=1;j<=k;j++) {
			int x=read();p.push_back(x);
		}
		int ans=1e18;
		do{
			int sum=0;	
//			int u=e[p[0]].u,v=e[p[0]].v,w=e[p[0]].w;	
//			if(k!=1) sum+=min(d[u][1],d[v][1])+w;
//			else sum+=min(d[u][1]+(v==n?0:d[n][v]),d[v][1]+(u==n?0:d[n][u]))+w;
			for(int j=1;j<=k;j++) {
				int u=e[p[j-1]].u,v=e[p[j-1]].v,w=e[p[j-1]].w;
				int lu,lv;
				if(j>=2) lu=e[p[j-2]].u,lv=e[p[j-2]].v;
				else lu=1,lv=1;
				f[j][0]=min(f[j-1][1]+d[lv][v],f[j-1][0]+d[lu][v])+w;
				f[j][1]=min(f[j-1][1]+d[lv][u],f[j-1][0]+d[lu][u])+w;
//				if(j<k) sum+=min(min(d[u][e[p[j-2]].u],d[v][e[p[j-2]].u]),min(d[u][e[p[j-2]].v],d[v][e[p[j-2]].v]))+w;
//				else sum+=min(min(d[u][e[p[j-2]].u]+(v==n?0:d[n][v]),d[v][e[p[j-2]].u]+(u==n?0:d[n][u])),min(d[u][e[p[j-2]].v]+(v==n?0:d[n][v]),d[v][e[p[j-2]].v]+(u==n?0:d[n][u])))+w;
			}			
			int j=k;
			int lu=e[p[j-1]].u,lv=e[p[j-1]].v;
			ans=min(ans,min(f[k][0]+d[lu][n],f[k][1]+d[lv][n]));
		}while(next_permutation(p.begin(),p.end()));
		cout<<ans<<endl;
	}
	return 0;
}

