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
// 	freopen("traffic.in","r",stdin);
// 	freopen("traffic.out","w",stdout);
}
const int N=510*510,M=2e6+50,K=505;
struct edge{
	int to,w,nxt;
}e[M*2];
int x1[K][K];
int tot=1;
int head[N];
void add(int u,int v,int w) {
	e[++tot].nxt=head[u],e[tot].to=v,e[tot].w=w;
	head[u]=tot;
}
void ad(int u,int v,int w) {
	add(u,v,w);add(v,u,w);
}
const int inf=1e15+7;
int n,m;
//int dep[N],vis[N],now[N];
//bool bfs() {
//	for(int i=1;i<=n*m+100;i++) dep[i]=inf,vis[i]=0; 
//	queue<int>q;
//	q.push(st);
//	dep[st]=0;vis[st]=1;
//	now[st]=head[st];
//	while(!q.empty()) {
//		int x=q.front();q.pop();
//		for(int i=head[x];i;i=e[i].nxt) {
//			int y=e[i].to,w=e[i].w;
//			if(!vis[y]&&w) {
//				now[y]=head[y];
//				dep[y]=dep[x]+1;
//				q.push(y);vis[y]=1;
//			} 
//		}
//	}
//	return dep[ed]<inf-10;
//} 
//int dfs(int x,int sum) {
//	int res=0;
//	if(x==ed) return sum; 
//	for(int i=now[x];i&&sum;i=e[i].nxt) {
//		now[x]=i;
//		int y=e[i].to,w=e[i].w;
//		if(dep[y]==dep[x]+1&&w) {
//			int flow=dfs(y,min(sum,w));
//			sum-=flow,res+=flow;
//			e[i].w-=flow,e[i^1].w+=flow;
//		}
//	}
//	return res;
//}
//int dinic() {
//	int ans=0;
//	while(bfs()) {
//		ans+=dfs(st,inf);
//	}	
//	return ans;
//}
//int id(int x,int y) {
//	return (x-1)*m+y; /**/
//}
void addd(int u,int v,int w){
	add(u,v,w);
	add(v,u,w);
}
int x2[K][K];
int id[K][K],ide[N];
struct ask{
	int x,y,z;
}p[K*10];
int t[N],r[N];
struct node{
	int v,w;
	bool operator < (node b) const{
		return w>b.w;
	}
};
int dis[N],vis[N];
void dij(int st) {
	priority_queue<node>q;
	memset(dis,0x3f,sizeof dis);
	memset(vis,0,sizeof vis);
	dis[st]=0;
	q.push(node{st,0});
	while(!q.empty()) {
		int x=q.top().v;q.pop();
		if(vis[x]) continue;
		vis[x]=1;
		for(int i=head[x];i;i=e[i].nxt) {
			int y=e[i].to,w=e[i].w;
			if(dis[y]>dis[x]+w) {
//				cout<<x<<" "<<y<<" "<<w<<endl;
				dis[y]=dis[x]+w;
				q.push(node{y,dis[y]});
			}
		}
	}
//	return dis[ed];	
}
int cost[K][K],dp[K][K];
void solve() {
	tot=1;
	memset(head,0,sizeof head);
	for(int i=2;i<=n;i++) {
		for(int j=1;j<=m;j++) {
			ad(id[i][j],id[i][j+1],x1[i-1][j]);
		}
	}
	for(int i=1;i<=n;i++) {
		for(int j=2;j<=m;j++) {
			ad(id[i][j],id[i+1][j],x2[i][j-1]);
		}
	}
	int k=read(),sumz=0;
	for(int i=1;i<=k;i++) {
		int x=read(),y=read(),z=read();
		p[i]=ask{x,y,z};
		sumz+=z;
	}
	if(sumz==0||sumz==k) return puts("0"),void();
	sort(p+1,p+1+k,[](ask a,ask b){
		return a.y<b.y;
	});
	memset(t,0,sizeof t);
	for(int i=1;i<=k;i++) t[p[i].y]=p[i].x;
	int P=(n+m)*2;
	for(int i=1;i<=(n+m)*2;i++) ad(ide[i],ide[i%P+1],t[i]);
	int cnt=0;
	memset(r,0,sizeof r);
	for(int i=1;i<=k;i++) {
		if(p[i].z!=p[i%k+1].z) r[p[i].y]=++cnt;
	}
	int cc=0;
	for(int i=1;i<=k;i++) {
		if(r[p[i].y]) {
			cc++;
			if(cc==cnt) continue;
			dij(ide[p[i].y%P+1]);
			for(int j=i;j<=k;j++) {
				if(r[p[j].y]) {
					int L=r[p[i].y],R=r[p[j].y];
					cost[L][R]=cost[R][L]=dis[ide[p[j].y%P+1]];
				}
			}
		}
	}
	int ans=inf;
//	cout<<cnt<<endl;
	for(int len=2;len<=cnt;len++) {
		for(int l=1;l<=cnt*2-len+1;l++) {
			int r=l+len-1;
			dp[l][r]=dp[l+1][r-1]+cost[(l-1)%cnt+1][(r-1)%cnt+1];
			for(int t=l+1;t<=r-1;t++) {
				dp[l][r]=min(dp[l][r],dp[l][t]+dp[t+1][r]);t++;
			}	
			if(len==cnt) {
				ans=min(ans,dp[l][r]);
			}
		}
	}
	cout<<ans<<endl;
} 
signed main(){
	fil();
	n=read(),m=read();
	int T=read();
	for(int i=1;i<=n-1;i++) {
		for(int j=1;j<=m;j++) {
			x1[i][j]=read();
		}
	} 
	int res=0;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=m-1;j++) {
			x2[i][j]=read();
		}
	}
	for(int i=1;i<=n+1;i++) {
		for(int j=1;j<=m+1;j++) id[i][j]=++res;
	}
	for(int i=1;i<=m;i++) ide[i]=id[1][i];
	for(int i=1;i<=n;i++) ide[i+m]=id[i][m+1];
	for(int i=1;i<=m;i++) ide[n+m+i]=id[n+1][m+2-i];
	for(int i=1;i<=n;i++) ide[n+2*m+i]=id[n+2-i][1];
	while(T--) {
		solve();
	}
	return 0;
}
