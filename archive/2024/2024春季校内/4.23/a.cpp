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
const int inf=1e9;
bool vis[N];
bool spfa() {
	for(int i=1;i<=n+10;i++) dep[i]=inf;
	memset(vis,0,sizeof vis); //
	now[st]=head[st];queue<int>q;
	q.push(st);
	vis[st]=1;
	dep[st]=0;
	while(!q.empty()) {
		int x=q.front();q.pop();vis[x]=0;
		for(int i=head[x];i;i=e[i].nxt) {
			int y=e[i].to;if(e[i].w==0) continue;
			if(dep[y]>dep[x]+e[i].val)	 {
				dep[y]=dep[x]+e[i].val;
				now[y]=head[y];
				if(!vis[y])q.push(y);
				vis[y]=1;
			}		
		}
	}
	return dep[ed]<inf-100;
}
int ret,res1; 
int dfs(int x,int sum) {	
	if(x==ed) {
		res1+=sum;
		return sum;
	}
	vis[x]=1;

	int res=0;
	for(int i=now[x];i&&sum;i=e[i].nxt) {
		int y=e[i].to,w=e[i].w;
		now[x]=i;
		if(dep[y]==dep[x]+e[i].val&&w&&!vis[y]) {
			int flow=dfs(y,min(sum,w));
			ret+=flow*e[i].val;
			sum-=flow,res+=flow;
			e[i].w-=flow,e[i^1].w+=flow;
		}
	}
	vis[x]=0;
	return res;
}
int dinic() {
	int ans=0;
	while(spfa()) {
		res1=0;
		dfs(st,inf);ans+=res1;
	}
	return ans;
}
int in[N],out[N],g[N],d[N];
int main(){
	//fil();
	n=read();
	m=read();
	int s=read(),t=read(),sum=0;
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),f=read(),w=read();
		if(w>=0) ad(u,v,f,w);
		else {
			//the min of (u,v) is f
			add(u,v,0,w);add(v,u,f,-w);
			in[v]+=f,out[u]+=f;
			sum+=f*w;
		}
	}
	st=n+1,ed=n+2;
	for(int i=1;i<=n;i++) {
		if(in[i]>out[i]) {
			ad(st,i,in[i]-out[i],0);
		}else{
			ad(i,ed,out[i]-in[i],0);
		}
	}
	ad(t,s,inf,0);
	int p=dinic();p=e[tot].w;
	int x=ret;ret=0;
	st=s,ed=t;
	e[tot].w=0;
	cout<<p+dinic()<<" ";
	cout<<sum+x+ret<<endl;
	return 0;
}
