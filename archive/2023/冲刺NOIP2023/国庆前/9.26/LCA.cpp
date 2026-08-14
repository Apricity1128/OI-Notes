#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=7e5+100;
int f[N][30],dep[N];
vector<int>s[N];
void dfs(int x,int fa){
	f[x][0]=fa,dep[x]=dep[fa]+1;
	for(int i=1;i<=__lg(dep[x]);i++) {
		f[x][i]=f[f[x][i-1]][i-1];
	}
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs(y,x);
	}
} 
int LCA(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	while(dep[x]>dep[y]) x=f[x][__lg(dep[x]-dep[y])];
	if(x==y) return x;
	for(int k=__lg(dep[x]);k>=0;k--) {
		if(f[x][k]!=f[y][k]) x=f[x][k],y=f[y][k];
	}
	return f[x][0];
}
int main(){
	int n=read(),m=read(),rt=read();
	for(int i=1;i<=n-1;i++) {
		int u=read(),v=read();
		s[u].push_back({v});
		s[v].push_back({u});
	}
	dfs(rt,0);
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		printf("%d\n",LCA(u,v));
	}
	return 0;
}

