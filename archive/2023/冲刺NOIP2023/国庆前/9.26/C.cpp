#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}	int n;
struct node{
	int v,w;
};
const int N=4e4+100;
vector<int>s[N];
bool vis[N];
int bfs(int a,int b){
	memset(vis,0,sizeof vis);
	queue<node>q;
	q.push(node{a,0});
	while(!q.empty()) {
		int x=q.front().v,w=q.front().w;q.pop();
		if(x==b) return w;
		if(vis[x]) continue;
		vis[x]=1;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i];
			if(!vis[y]) q.push(node{y,w+1});
		}
	}
}
int main()
{
	freopen("drive.in","r",stdin);
	freopen("drive.out","w",stdout);
	n=read();
	for(int i=1;i<n;i++) {
		s[i].push_back(i+1);
		s[i+1].push_back(i);
	}
	s[n].push_back(1);
	s[1].push_back(n); 
	for(int i=1;i<=n-3;i++) {
		int u=read(),v=read();
		s[u].push_back(v);
		s[v].push_back(u); 
	}
	int q=read();
	for(int i=1;i<=q;i++) {
		int u=read(),v=read();
		printf("%d\n",bfs(u,v));
	}
	return 0;
}

