#include <bits/stdc++.h>
#define int long long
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
	freopen("return5.in","r",stdin);
	freopen("return.out","w",stdout);
}
struct line{
	int u,v,a;
};
struct node{
	int v,w;
	bool operator < (node b) const{
		return w>b.w;
	}
};
bool cmp(line a,line b){
	return a.a>b.a;
}
const int N=4e5+500;
line l[N];
vector<node>s[N];
int d[N*2],vis[N]; 
//Our spfa did what to you?
void spfa() {
	queue<int>q;
	memset(d,0x3f,sizeof d);
	memset(vis,0,sizeof vis);
	d[1]=0;
	q.push(1);
	vis[1]=1;
	while(!q.empty()) {
		int x=q.front();q.pop();
		vis[x]=0;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,w=s[x][i].w;
			if(d[y]>d[x]+w) {
				d[y]=d[x]+w;
				if(!vis[y]) {
					vis[y]=1;
					q.push(y);
				}
			}
		}
	}
}
void dij() {
	memset(d,0x3f,sizeof d);
	memset(vis,0,sizeof vis);
	priority_queue<node>q;
	q.push(node{1,0});
	d[1]=0;
	while(!q.empty()){
		int x=q.top().v;
		q.pop();
		if(vis[x]) continue;
		vis[x]=1;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,w=s[x][i].w;
			if(d[y]>d[x]+w) {
				d[y]=d[x]+w;
				q.push(node{y,d[y]});
			}
		}
	}
}
int f[N*2];
int find(int x) {
	if(f[x]==x) return x;
	return f[x]=find(f[x]);
}
int n,m;
int h[N][21],g[N][21],w[N];
void work() {
	n=read(),m=read();
	for(int i=1;i<=n;i++) s[i].clear();
	
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read(),a=read();
		l[i]=line{u,v,a};
		s[u].push_back(node{v,w});
		s[v].push_back(node{u,w});
	}
	sort(l+1,l+1+m,cmp);
//	spfa();	
	dij();
//	for(int i=1;i<=n;i++) cout<<d[i]<<endl;
	int cnt=n;
	for(int i=1;i<=2*n;i++) f[i]=i;
	memset(w,0x3f,sizeof w);
	for(int i=1;i<=m;i++) {
		int u=l[i].u,v=l[i].v,a=l[i].a;
		int x=find(u),y=find(v);
		if(x==y) continue;
		h[x][0]=h[y][0]=f[x]=f[y]=++cnt;
		w[cnt]=min(w[x],min(w[y],a));
		g[x][0]=g[y][0]=w[cnt];
//		cout<<x<<" "<<y<<" - "<<w[cnt]<<endl;
		d[cnt]=min(d[x],d[y]);
	}
	
	for(int j=1;j<=20;j++) {
		for(int i=1;i<=cnt;i++) {
			h[i][j]=h[h[i][j-1]][j-1];
			g[i][j]=min(g[i][j-1],g[h[i][j-1]][j-1]);
		}
	}
	int q=read(),k=read(),S=read(),las=0; 
	while(q--) {
		int v=read(),p=read();
		v=(v+k*las-1)%n+1;
		p=(p+k*las)%(S+1);
		for(int i=20;i>=0;i--) {
			if(h[v][i]&&g[v][i]>p) v=h[v][i];
		}
		las=d[v];
		printf("%lld\n",las);
	}
}

signed main(){
//	fil();
	int T=read();
	while(T--) work();
	return 0;
}

