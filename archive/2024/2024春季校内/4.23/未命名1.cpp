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
	e[++tot].nxt=head[u],e[tot].to=v,e[tot].w=w,e[tot].val=z;
	head[u]=tot;
} 
void ad(int u,int v,int w,int z) {
	add(u,v,w,z);add(v,u,0,-z);
} 
int st,ed,n,m;
int d[N],vis[N];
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
}
int in[N],out[N],g[N];
int main(){
	//fil();
	n=read();
	int res=0;	st=n+2,ed=n+3;int ee=n+1;

	for(int i=1;i<=n;i++) {
		int k=read();
		for(int j=1;j<=k;j++) {
			int b=read(),t=read();
			res+=t;
			ad(i,b,inf,t);
//			++in[b],--in[i];
			in[b]+=1,out[i]+=1;
		}
	}
	for(int i=2;i<=n;i++) {
		ad(i,ee,inf,0);
	}	
	
	for(int i=1;i<=n+1;i++) {
		if(in[i]-out[i]>0) {
			ad(st,i,in[i]-out[i],0);
		}
		else{
			ad(i,ed,-in[i]+out[i],0);
		}
	}
	ad(ee,1,inf,0); 
//	dinic();
	while(SPFA()) dfs(st,inf);
	cout<<res+ret<<endl;
	return 0;
}

