#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("eat.in","r",stdin);
	freopen("eat.out","w",stdout);
}
const int N=1e6+50;
int cnt[3000],siz[N];
vector<int>s[N],d;
void dfs(int x,int fa){
	siz[x]=1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i];
		if(y==fa) continue;
		dfs(y,x);
		siz[x]+=siz[y];
		
	}
	for(int i=0;i<d.size();i++) {
		if(siz[x]%d[i]==0) cnt[i]++;
	}
	return ;
}
int main(){
	fil();
	int n=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u);
	}
	for(int i=1;i<=n;i++) {
		//n/k k|siz[i] 
		if(n%i==0) {
			d.push_back(i);
		}
	}
	dfs(1,0);
	int ans=0;
	for(int i=0;i<d.size();i++) {
		if(cnt[i]>=n/d[i]) ans++;
	}
	cout<<ans<<endl;
	return 0;
}

