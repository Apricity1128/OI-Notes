#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
const int N=5e3+100,M=2e5+100;
struct egde{
	int to,w,nxt,c;
}e[M];
int tott=1;
int head[N];
void add(int u,int v,int w,int c){
	e[++tott].to=v,e[tott].w=w,e[tott].c=c;
	e[tott].nxt=head[u],head[u]=tott;
	return ;
}
int n,m;
int s,t;
const int inf=0x3f3f3f3f;
int dep[N],d[N],vis[N];
bool SPFA() {
	queue<int>q;
	memset(dep,0x3f,sizeof dep); 
	memset(d,0x3f,sizeof d);
	memset(vis,0,sizeof vis);
	dep[s]=0;
	d[s]=0;
	vis[s]=1;
	q.push(s);
	while(!q.empty()) {
		int u=q.front();q.pop();
		vis[u]=0;
//		if(u==t) return 1;
		for(int i=head[u];i;i=e[i].nxt){
			int v=e[i].to,w=e[i].w,c=e[i].c;
			if(d[v]>d[u]+c&&w) {
				d[v]=d[u]+c;
				if(!vis[v]) {
					q.push(v);
					vis[v]=1;
				}
			}
		}
	}
	return d[t]<inf-100;
}
int ret=0;
int dfs(int x,int sum) {
	if(x==t||!sum) return sum;
	vis[x]=1;
	int res=0;
	for(int i=head[x];i&&sum;i=e[i].nxt) {
		int v=e[i].to,w=e[i].w;
		if(!vis[v]) 
		if(d[v]==d[x]+e[i].c&&w) {
			int flow=dfs(v,min(w,sum));
			if(flow==0) {
				dep[v]=inf;
			}
			ret+=e[i].c*flow;
			sum-=flow;
			res+=flow;
			e[i].w-=flow;
			e[i^1].w+=flow;
		}
	} 
	vis[x]=0;
	return res;
}
int main(){
	//fil();
	n=read(),m=read();
	s=read(),t=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read(),c=read();
		add(u,v,w,c);
		add(v,u,0,-c);
	}
	int ans1=0,ans2=0;
	while(SPFA()) {
//		cout<<1<<endl;
		ans1+=dfs(s,inf);
	}		
	cout<<ans1<<" "<<ret;
	return 0;
}

