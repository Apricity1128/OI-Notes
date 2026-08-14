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
const int N=1e6+500;
int deg[N];
vector<int>s[N],v;
void dfs(int x,int fa) {
	if(deg[x]==1) {
		v.push_back(x);
	}
	for(int y:s[x]) {
		if(y==fa) continue;
		dfs(y,x);
	}
}
signed main(){
	//fil();
	int n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
		deg[u]++,deg[v]++;
	} 
	int rt=1;
	for(int i=1;i<=n;i++) {
		if(deg[i]>1) rt=i;
	}
	dfs(rt,0);
	int m=(v.size()+1)/2;
	cout<<m<<"\n";
	m=(v.size())/2;
	for(int i=0;i+m<v.size();i++) {
		cout<<v[i]<<" "<<v[i+m]<<"\n";
	}
	return 0;
}


