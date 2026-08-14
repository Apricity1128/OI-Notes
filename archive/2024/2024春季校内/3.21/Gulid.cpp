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
const int N=2e5+500;
vector<int>s[N];
int col[N];
void dfs(int x) {
	for(int y:s[x]) {
		if(!col[y]) {
			col[y]=(col[x]==1?2:1);
			dfs(y);
		}
	}
}
int main(){
	//fil();
	int	n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		s[u].push_back(v);s[v].push_back(u);
	}
	for(int i=1;i<=n;i++) {
		if(s[i].size()==0) return puts("NIE"),0;
	}
	for(int i=1;i<=n;i++) {
		if(!col[i]) col[i]=1,dfs(i);
	}
	puts("TAK");
	for(int i=1;i<=n;i++) {
		if(col[i]==1) puts("K");else puts("S"); 
	} 
	return 0;
}

