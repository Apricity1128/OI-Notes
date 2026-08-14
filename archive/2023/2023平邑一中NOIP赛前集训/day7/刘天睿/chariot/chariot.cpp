#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("chariot.in","r",stdin);
	freopen("chariot.out","w",stdout);
}
int n,m;
int max1,d1;
const int N=1e5+100;
int dep[N],dfn[N];
vector<int>s[N];
void dfs1(int x,int fa){
	dfn[x]=1;
	dep[x]=dep[fa]+1;
	if(dep[x]>max1) {
		max1=dep[x];
		d1=x;
	}
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs1(y,x);
	}
}
int d2[N],max2;
void dfs2(int x,int fa){
	d2[x]=d2[fa]+1;
	if(d2[x]>max2) {
		max2=d2[x];
	}
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs2(y,x);
	}
}
int main(){
//	fil();
	n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	int ans=0;
	for(int i=1;i<=n;i++) {
		if(!dfn[i]) {
			dfs1(i,0);
			dfs2(d1,0);
			ans+=max2;
			max1=max2=d1=0;
		}
	}
	cout<<ans;
	return 0;
}

