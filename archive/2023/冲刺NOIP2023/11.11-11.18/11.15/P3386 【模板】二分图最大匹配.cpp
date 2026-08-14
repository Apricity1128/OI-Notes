#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
const int N=1055,M=1e5+100;
struct egde{
	int to,nxt,w;
}e[M];
int head[N];
int now[N];
int tot=1;
void add(int u,int v,int w){
	e[++tot].to=v,e[tot].nxt=head[u],e[tot].w=w;head[u]=tot;
} 
int dep[N];
const int inf=1e9+7;
int n;
bool bfs(int st,int t) {
	for(int i=1;i<=n;i++) dep[i]=inf;
	dep[st]=0;
	now[st]=head[st];
	queue<int>q;
	q.push(st);
	while(!q.empty()) {
		int x=q.front();q.pop();
//		cout<<x<<endl;
		if(x==t) return 1;
		for(int i=head[x];i;i=e[i].nxt) {
			int y=e[i].to;
			if(e[i].w==0||dep[y]<inf-10) continue;
			dep[y]=dep[x]+1;
			q.push(y);	
			now[y]=head[y];
		}		
		
	}
//	cout<<"?";
	return 0;
}
int t;
int dfs(int x,int sum) {
//	cout<<sum<<endl;
	int res=0;
	if(x==t||sum==0) return sum;
	for(int i=now[x];i&&sum;i=e[i].nxt){
		now[x]=i;
		int y=e[i].to,w=e[i].w;
		if(dep[y]==dep[x]+1&&w) {
			int flow=dfs(y,min(sum,w));
			sum-=flow;
			res+=flow;
			e[i].w-=flow;
			e[i^1].w+=flow;
		}
	}
	return res;
}
signed main() {
	n=read();
	int m=read(),s=read();
	t=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		add(u,v,w);
		add(v,u,0);
	}
	int ans=0;
	while(bfs(s,t)) ans+=dfs(s,inf);
	cout<<ans<<endl;
	return 0;
}

