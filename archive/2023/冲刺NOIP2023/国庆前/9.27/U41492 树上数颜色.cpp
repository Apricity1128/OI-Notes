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
int n,m;
int c[N],ans[N];
vector<int>s[N];
int siz[N],son[N];
void dfs1(int x,int fa){
	int maxson=-1;
	siz[x]=1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs1(y,x);
		if(siz[y]>=maxson) {
			maxson=siz[y];
			son[x]=y;
		}
		siz[x]+=siz[y];
	}
}
int cnt[N];
int dfs3(int x,int fa,int mson){
	int sum=0;
	if(cnt[c[x]]==0) sum++;
	cnt[c[x]]++;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa||y==mson) continue;
		sum+=dfs3(y,x,mson);
	}
	return sum;
}
void init(int x,int fa){
	cnt[c[x]]=0;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		init(y,x);
	}
}
void dfs2(int x,int fa) {
	int sum=0;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa||y==son[x]) continue;
		dfs2(y,x);
		init(y,x);
	}
	if(son[x]) dfs2(son[x],x);
	ans[x]+=ans[son[x]];	
	ans[x]+=dfs3(x,fa,son[x]);
}
int main(){
	n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	dfs1(1,0); 
	for(int i=1;i<=n;i++) c[i]=read();
	dfs2(1,0);
	m=read();
	for(int i=1;i<=m;i++) {
		int x=read();
		printf("%d\n",ans[x]);
	}
	return 0;
}

