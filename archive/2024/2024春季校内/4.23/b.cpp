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
const int N=3e3+5,M=3e5+5; /**/
int head[N],now[N],dep[N]; 
struct edge{
	int to,nxt,w,val;
}e[M*5];
int tot=1;
void add(int u,int v,int w,int z) {
	e[++tot].nxt=head[u],e[tot].to=v,e[tot].w=w;
	e[tot].val=z;
	head[u]=tot;
} 
int d[N],vis[N]; 
int st,ed,n,m;
const int inf=1e9;
bool SPFA() {
	queue<int>q;
	memset(d,0x3f,sizeof d);
	memset(vis,0,sizeof vis);
	vis[st]=1;
	now[st]=head[st];
	q.push(st);
	d[st]=0;
	while(!q.empty()) {
		int u=q.front();q.pop();
		vis[u]=0;
		for(int i=head[u];i;i=e[i].nxt){
			int v=e[i].to,w=e[i].w,c=e[i].val;
			if(d[v]>d[u]+c&&w) {
				d[v]=d[u]+c;
				now[v]=head[v];
				if(!vis[v]) {
					q.push(v);
				}
			}
		}
	}
	return d[ed]<inf-100;
}
int ret=0;
int dfs(int x,int sum) {
	if(x==ed||!sum) return sum;
	vis[x]=1;
	int res=0;
	for(int i=now[x];i&&sum;i=e[i].nxt) {
		now[x]=i;
		int v=e[i].to,w=e[i].w;
		if(!vis[v]) 
		if(d[v]==d[x]+e[i].val&&w) {
			int flow=dfs(v,min(w,sum));
			if(flow==0) {
				dep[v]=inf;
			}
			ret+=e[i].val*flow;
			sum-=flow;
			res+=flow;
			e[i].w-=flow;
			e[i^1].w+=flow;
		}
	} 
	vis[x]=0;
	return res;
}void ad(int x,int y,int w,int z) {
	add(x,y,w,z),add(y,x,0,-z);
}
int f[N];
int find(int x) {
	if(f[x]==x) return x;
	return f[x]=find(f[x]);
}
void merge(int x,int y) {
	int u=find(x),v=find(y);
	if(u==v) return ;
	f[u]=v;
}
void work() {
	n=read(),m=read();tot=1;
	st=n*2+1,ed=n*2+2;
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		ad(u+n,v,1,1);
	}
	for(int i=1;i<=n;i++) {
		ad(st,i+n,1,1);
		ad(i,ed,1,1);
	}
	int ans=0;
	while(SPFA()) {
		ans+=dfs(st,inf);
	}	
	for(int i=1;i<=n;i++) f[i]=i;
	for(int i=n+1;i<=2*n;i++) {
		for(int j=head[i];j;j=e[j].nxt) {
			int v=e[j].to,w=e[j].w;
			if(v!=ed&&v!=st)  {
				if(w==0)		merge(i-n,v);

			} 
		}
	}
	for(int i=1;i<=n;i++) {
		if(f[i]==i) {
			for(int j=1;j<=n;j++) {
				if(find(j)==i) cout<<j<<" ";
			}
			cout<<endl;
		}
	}
	cout<<n-ans<<endl;
	
}
int main(){
	work();
	return 0;
}

