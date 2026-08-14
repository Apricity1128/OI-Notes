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
const int N=2e6+5,M=6e6+5;
struct edge{
	int to,nxt,w;
}e[M];
int tot=1;
int head[N];
//vis[N],dep[N],now[N];
void add(int u,int v,int w) {
	e[++tot].nxt=head[u],e[tot].w=w,e[tot].to=v;
	head[u]=tot;
} 
void ad(int u,int v,int w) {
	add(u,v,w);add(v,u,w);
}
void addd(int u,int v,int w) {
	add(u,v,w);add(v,u,w);
}
int st,ed,n,m;
//const int inf=1e15+5;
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
int num(int x,int y) {
	return (x-1)*n+y;
}
struct node{
	int v,w;
	bool operator < (node b) const{
		return w>b.w;
	}
};
int dis[N],vis[N];
int dij() {
	priority_queue<node>q;
	memset(dis,0x3f,sizeof dis);
	dis[st]=0;
	q.push(node{st,0});
	while(!q.empty()) {
		int x=q.top().v;q.pop();
		if(vis[x]) continue;
		vis[x]=1;
		for(int i=head[x];i;i=e[i].nxt) {
			int y=e[i].to,w=e[i].w;
			if(dis[y]>dis[x]+w) {
				dis[y]=dis[x]+w;
				q.push(node{y,dis[y]});
			}
		}
	}
	return dis[ed];	
}
const int C=1e3+5;
int a[C][C],b[C][C],c[C][C];
signed main(){
//	fil();
	n=read()+1;
	m=n;
    ed=n*n+1; st=0;

    int s=st,t=ed;
    for(int i=1;i<=n;++i)
    {
        for(int j=1;j<n;++j)
        {
            int val=read();
            if(i==1) add(s,num(i,j),val);
            else if(i==n) add(num(i-1,j),t,val);
            else add(num(i-1,j),num(i,j),val);
        }
    }
    for(int i=1;i<n;++i)
    {
        for(int j=1;j<=n;++j)
        {
            int val=read();
            if(j==1) add(num(i,j),t,val);
            else if(j==n) add(s,num(i,j-1),val);
            else add(num(i,j),num(i,j-1),val);
        }
    }
    for(int i=1;i<=n;++i)
    {
        for(int j=1;j<n;++j)
        {
                   int val=read();

            if(i==1) add(num(i,j),s,val);
            else if(i==n) add(t,num(i-1,j),val);
            else add(num(i,j),num(i-1,j),val);
        }
    }
    for(int i=1;i<n;++i)
    {
        for(int j=1;j<=n;++j)
        {
             int val=read();
           if(j==1) add(t,num(i,j),val);
            else if(j==n) add(num(i,j-1),s,val);
            else add(num(i,j-1),num(i,j),val);
        }
    }	
    cout<<dij()<<endl;
	return 0;
}

