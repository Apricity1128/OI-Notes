#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=1e5+100;
int w[N],x[N],y[N];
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
int n,m;
vector<int>key[N],ans[N];
int calc(int x,int y) {
	int lca=LCA(x,y),res=0;
	bitset<1010>b,c;
	while(x!=lca) {
		for(int i=0;i<key[x].size();i++) {
			b[key[x][i]]=1;
		}
		for(int i=0;i<ans[x].size();i++) {
			if(b[ans[x][i]]==1) res+=w[ans[x][i]];
		}
		x=f[x][0];
	}
	for(int i=0;i<key[x].size();i++) {
		b[key[x][i]]=1;
	}
	for(int i=0;i<ans[x].size();i++) {
		if(b[ans[x][i]]==1) res+=w[ans[x][i]];
	}
	while(y!=lca){
		for(int i=0;i<ans[y].size();i++) {
			c[ans[y][i]]=1;
			if(b[ans[y][i]]==1) res+=w[ans[y][i]];
		}
		for(int i=0;i<key[y].size();i++) {
			if(c[key[y][i]]==1) res+=w[key[y][i]];
		}
		y=f[y][0];
	}
	return res;
}
void fil(){
	freopen("score.in","r",stdin);
	freopen("score.out","w",stdout);
}
int main(){
	fil();
	n=read(),m=read();
	int tag1=1,tag2=1;
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	dfs(1,0);
	for(int i=1;i<=m;i++) {
		int x=read(),y=read();
		if(x!=y) tag1=0;
		if(x!=1) tag2=0;
		w[i]=read();
		ans[x].push_back(i);
		key[y].push_back(i);
	}
if(n<=1000) {
	int res=0;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			res=max(res,calc(i,j));
		}
	}
	cout<<res<<endl;
	return 0;
}else if(tag1==1){
		
}else if(tag2==2) {
	
}
	return 0;
}

