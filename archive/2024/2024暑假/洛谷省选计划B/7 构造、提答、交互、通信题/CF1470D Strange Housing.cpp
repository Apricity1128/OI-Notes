#include <bits/stdc++.h>
#define ll long long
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
const int N=3e5+500;
vector<int>s[N];
int lft[N],vis[N];
void dfsR(int x);
void dfsL(int x) {
	vis[x]=1;
	for(int y:s[x]) {
		lft[y]=1;
		
	}
	for(int y:s[x]) {
		dfsR(y);
	}
}
vector<int>ans;
void dfsR(int x) {
	vis[x]=1;
	for(int y:s[x]) {
		if(lft[y]==0) ans.push_back(y),lft[y]=1,dfsL(y);
	}
}
void work() {
	int n=read(),m=read();
	for(int i=1;i<=n;i++) {
		s[i].clear();vis[i]=lft[i]=0;
	}
	ans.clear();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();s[u].push_back(v);s[v].push_back(u);
	}
	lft[1]=1;
	ans.push_back(1);
	dfsL(1);
	for(int i=1;i<=n;i++) {
		if(vis[i]==0) return puts("NO"),void();
	}
	puts("YES");
	cout<<ans.size()<<endl;
	for(int x:ans) {
		cout<<x<<" ";
	}
	cout<<"\n";
}
int main(){
//	fil();
	int T=read();
	while(T--) work();	
	return 0;
}

