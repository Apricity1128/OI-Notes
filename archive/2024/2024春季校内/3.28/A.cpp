#include <bits/stdc++.h>
#define ll long long
#define db if(0)
#define il inline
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
int n,k;
const int N=2e5+55;
int f[N],val[N],_fa[N];
int dep[N];
vector<int>s[N];
void dfs(int x,int fa) {
	_fa[x]=fa;
	dep[x]=dep[fa]+1;
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
		val[x]+=val[y];
	}	
} 
void dfs1(int x,int fa) {
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs1(y,x);
		if(val[y]>=1) f[x]+=f[y]+2;
	}
}
int ans=-1;
int ansid=1e9;
void dfs2(int x,int fa,int len) {
	if(len>ans) {
		ans=len,ansid=x;
	}else if(len==ans) {
		ansid=min(ansid,x);
	}
	for(int y:s[x]) {
		if(y==fa) continue;
		if(val[y]) dfs2(y,x,len+1);
	}
}

void dfs3(int x,int fa,int len) {
	if(len>ans) {
		ans=len,ansid=x;
	}else if(len==ans) {
		ansid=min(ansid,x);
	}
	for(int y:s[x]) {
		if(y==fa) continue;
		if(val[y]) dfs3(y,x,len+1);
	}
}
int m;
int main(){
	//fil();
	n=read(),m=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
	}
	int p,pp=n;vector<int>ss;
	for(int i=1;i<=m;i++) {
		p=read();
		ss.push_back(p);
		val[p]=1;
	}
	if(n==1) {
		cout<<1<<endl<<0<<endl; return 0;
	}
	dfs(p,0);dfs1(p,0);
	dfs2(p,0,0);
	int t=ansid;
	ans=0; 
	memset(val,0,sizeof val);
	for(int x:ss) val[x]=1;
	dfs(t,0);
	dfs3(t,0,0);
//	cout<<t<<" "<<ansid<<endl; 
	cout<<min(t,ansid)<<endl;
	cout<<f[p]-ans<<endl;
	return 0;
}
/*
2 1
1 2
1

*/
