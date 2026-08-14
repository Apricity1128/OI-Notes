#include <bits/stdc++.h>
using namespace std;
int read(){
	int h=0;char c=getchar();
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+c-'0',c=getchar();
	return h;
}
const int N=2e5+100,M=5e5+100;;
int n,m,k;
int dis[N],d[N],home[N],out[N];
int vis[N];
int cnt=1,fir[M],nxt[M],to[M],val[M];
inline void add(int u, int v,int w) {
	to[++cnt] = v;
	val[cnt] = w;
	nxt[cnt] = fir[u];
	fir[u] = cnt;
}
int dfs(int x){
//	if(dis[x]>INF) return ;
	if(dis[x]) return dis[x];
	if(home[x]) return dis[x]=0;
	vis[x]=1;
	vector<int>c;	
	for(int i=fir[x];i;i=nxt[i]){
		int y=to[i],w=val[i];	
		if(dis[y]) c.push_back(w+dis[y]);
		else if(home[y]) c.push_back(w);
		else if(!vis[y]) c.push_back(dfs(y)+w);
	}
	sort(c.begin(),c.end());
	vis[x]=0;
	return dis[x]=c[d[x]];
}
int main(){
	freopen("maze.in","r",stdin);
	freopen("maze.out","w",stdout);

	n=read(),m=read(),k=read();
	for(int i=1;i<=k;i++) {
		int x=read();
		home[x]=1;
	}
	for(int i=1;i<=n;i++) d[i]=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		out[u]++,out[v]++;
		add(u,v,w);
		add(v,u,w);
	}
	for(int i=1;i<=n;i++) 
		if(out[i]<=d[i]) {
			dis[i]=0x3f3f3f3f;
	}
	int x=dfs(1);
	if(x>=0x3f3f3f3f-10){
		cout<<-1;
	}else{
		cout<<x;
	}
	return 0;
}

