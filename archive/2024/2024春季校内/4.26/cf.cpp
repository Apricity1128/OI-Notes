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
//Please clever Chen xia for me kaiwu+ 
struct edge{
	int to,w,nxt;
}e[600005];
const int N=5e5+5;
int head[N],dep[N],tot=1;
void add(int u,int v,int w) {
	e[++tot].to=v,e[tot].nxt=head[u],head[u]=tot,e[tot].w=w;
}
void ad(int u,int v,int w) {
	add(u,v,w);add(v,u,0); 
}
const int inf=1e9+7;
int st,ed;
bool bfs() {
	for(int i=1;i<=ed;i++) dep[i]=inf;
	queue<int>q;dep[st]=0,q.push(st);
	while(!q.empty()) {
		int x=q.front();q.pop();
		for(int i=head[x];i;i=e[i].nxt) {
			int y=e[i].to,w=e[i].w;
			if(w&&dep[y]>inf-10) {
				dep[y]=dep[x]+1;
				q.push(y);
			}
		}
	}
	return dep[ed]<inf-10;
}
int dfs(int x,int sum) {
	if(x==ed) return sum;
	int res=0;
	for(int i=head[x];i&&sum;i=e[i].nxt) {
		int y=e[i].to,w=e[i].w;
		if(dep[y]==dep[x]+1&&w) {
			int flow=dfs(y,min(sum,w));
			e[i].w-=flow,e[i^1].w+=flow;
			sum-=flow,res+=flow;
		}
	}
	return res;
}
int dinic() {
	int ans=0;
	while(bfs()) {
		ans+=dfs(st,inf);
	} 
	return ans;
}
int vis[N];
int n,m;
void dfs2(int x) {
//	cout<<x<<endl;
	if(!vis[x]&&x<=n) return ;
	if(vis[x]&&x>n) return ;
	if(x<=n) {
		vis[x]=0;
		for(int i=head[x];i;i=e[i].nxt) {
			if(e[i].w) dfs2(e[i].to); 
		}
	}else{
		vis[x]=1;
		for(int i=head[x];i;i=e[i].nxt) {
			if(!e[i^1].w) dfs2(e[i].to);
		}
	}
}
int f[110][110],id[N];
void work() {
	n=read(),m=read();
	memset(f,0x3f,sizeof f);
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		f[u][v]=1;
	}
	st=n*2+1,ed=n*2+2;
	for(int i=1;i<=n;i++) {
		ad(st,i,1);	id[i]=tot-1;
		ad(i+n,ed,1);vis[i]=1;f[i][i]=1;
	}
	for(int k=1;k<=n;k++) {
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=n;j++) {
				f[i][j]=min(f[i][j],f[i][k]+f[k][j]);
			}
		}
	}

	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			if(i==j) continue;
			if(f[i][j]<inf-1000) {
				ad(i,j+n,1);
			}
		}
	}
	
	int ans=n-dinic();
	cout<<ans<<endl;
	for(int i=1;i<=n;i++) {
		if(e[id[i]].w) dfs2(i);
	}
	for(int i=1;i<=n;i++) {
		cout<<((vis[i]|vis[i+n])^1);
	}
	cout<<endl;
	for(int k=1;k<=n;k++) {
		memset(head,0,sizeof head),tot=1;
		int cnt=0;
		for(int i=1;i<=n;i++) {
			if(i!=k&&f[i][k]>=inf-100) cnt++,ad(st,i,1),ad(i+n,ed,1);
		}
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=n;j++) {
				if(i!=j&&i!=k&&f[i][j]<inf-100) ad(i,j+n,1);
			}
		}
		if(ans-1==cnt-dinic()) cout<<1;
		else cout<<0;
	}
	cout<<endl;
} 
int main(){
	//fil();
	int T=1;
	while(T--) work();
	return 0;
}
