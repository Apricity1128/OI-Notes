#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll n,k,c,t;
ll read(){
	ll h=0;char c=getchar();
	while(c<'0'||c>'9') c=getchar();
	while(c>='0'&&c<='9') {
		h=(h<<1)+(h<<3)+c-'0';
		c=getchar();
	}
	return h;
}
const int N=2e5+100;
vector<int>s[N];
int d1[N],d2[N],dep[N];
void dfs(int u,int fa){
	dep[u]=dep[fa]+1;
	for(int i=0;i<s[u].size();i++){
		int v=s[u][i];
		if(v==fa)continue;
		dfs(v,u);
	}
}
void dfs1(int u,int fa){
	d1[u]=d1[fa]+1;
	for(int i=0;i<s[u].size();i++){
		int v=s[u][i];
		if(v==fa)continue;
		dfs1(v,u);
	}
}
void dfs2(int u,int fa){
	d2[u]=d2[fa]+1;
	for(int i=0;i<s[u].size();i++){
		int v=s[u][i];
		if(v==fa)continue;
		dfs2(v,u);
	}
}
int main(){
	t=read();
while(t--){
	n=read(),k=read(),c=read();
	for(int i=1;i<=n;i++) {
		s[i].clear();d1[i]=d2[i]=dep[i]=0;
	}
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	dfs(1,0);
	int maxx=0,x=0;
	for(int i=1;i<=n;i++) {
		if(dep[i]>maxx){
			maxx=dep[i],x=i;
		}
	}
	dfs1(x,0);
	maxx=0;
	int y=0;
	for(int i=1;i<=n;i++) {
		if(d1[i]>maxx){
			maxx=d1[i],y=i;
		}
	}
//	cout<<x<<" ?"<<y<<endl;
	dfs2(y,0);
	ll ans=0;
	for(int i=1;i<=n;i++){
//		cout<<i<s<"# "<<-(dep[i]-1)*c+max(d1[i]-1,d2[i]-1)*k<<endl;
		ans=max(ans,-(dep[i]-1)*c+max(d1[i]-1,d2[i]-1)*k );
	}
	cout<<ans<<endl;
}
	return 0;
}
