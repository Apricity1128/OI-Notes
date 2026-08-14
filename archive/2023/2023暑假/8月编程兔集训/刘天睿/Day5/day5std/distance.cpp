#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,y=1;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-')y=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*y;
}
const int N=3005;
int n,m;
int f[N][N],g[N][N],a[N],mdp[N];
int frt[N],nxt[2*N],to[2*N],cnt;
void add_edge(int u,int v){
	cnt++;
	nxt[cnt]=frt[u];
	frt[u]=cnt;
	to[cnt]=v;
	return;
}
int get_dp(int u,int fa){
	mdp[u]=1;
	for(int i=frt[u];i;i=nxt[i]){
		int v=to[i];
		if(v==fa)continue;
		mdp[u]=max(mdp[u],get_dp(v,u)+1); 
	}
	return mdp[u];
}
void solve(int u,int fa,int ck){
	for(int i=1;i<=mdp[u];i++)f[u][i]=0;
	if(a[u]==1)f[u][1]=1;
	for(int i=frt[u];i;i=nxt[i]){
		int v=to[i];
		if(v==fa)continue;
		solve(v,u,ck);
		for(int j=1;j<=mdp[u];j++) g[u][j]=f[u][j];
		for(int j=1;j<=mdp[v];j++) g[u][j+1]=max(g[u][j+1],f[v][j]);
		for(int j=1;j<=mdp[v];j++){
			for(int k=1;k<=ck-j+1;k++) g[u][max(j+1,k)]=max(g[u][max(j+1,k)],f[u][k]+f[v][j]);
		}
		for(int j=1;j<=mdp[u];j++) f[u][j]=g[u][j];
	}
	return;
}
signed main(){
	freopen("distance.in", "r", stdin);
	freopen("distance.out", "w", stdout);
	n=read(),m=read();
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		add_edge(u,v);
		add_edge(v,u);
	}
	get_dp(1,0);
	int l=0,r=n;
	while(l<=r){
		int mid=(l+r)>>1;
		solve(1,0,mid);
		int ans=0;
		for(int i=1;i<=mdp[1];i++)ans=max(ans,f[1][i]);
		if(ans>=m)r=mid-1;
		else l=mid+1;
	}
	printf("%d\n",l);
	return 0;
}
/*
6 3
1 1 0 1 1 1
1 2
1 3
1 4
3 5
3 6

9 4
1 0 1 0 1 0 0 1 1
1 2
2 4
2 3
4 5
1 6
6 7
6 8
7 9
*/
