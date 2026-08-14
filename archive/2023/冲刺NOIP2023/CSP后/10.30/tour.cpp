#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("tour.in","r",stdin);
	freopen("tour.out","w",stdout);
}
const int N=3e5+100,M=1e6+100;
int fd[310][310];
int tag[N];
int n,m,K;
void work1() {
	memset(fd,0x3f,sizeof fd);
	for(int i=1;i<=n;i++) fd[i][i]=0;
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		fd[u][v]=min(fd[u][v],w);
	}
	int ans=1e18;
	for(int i=1;i<=K;i++) tag[read()]=1;
	for(int k=1;k<=n;k++) {
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=n;j++) {
				if(j==i) continue;
				fd[i][j]=min(fd[i][k]+fd[k][j],fd[i][j]);
				if(tag[i]&&tag[j]) ans=min(ans,fd[i][j]);
			}
		}
	}
	cout<<ans<<endl;
	return ;
}
struct node{
	int v,w;
	bool operator < (const node b) const{
		return w>b.w;
	} 
};
priority_queue<node>q;
int d1[N],vis[N],f1[N];
vector<node>s[N],d[N];
int dij1(int st) {
	int ans=1e18;
	memset(d1,0x3f,sizeof d1);
	memset(vis,0,sizeof vis);
	d1[st]=0;
	while(!q.empty()) q.pop();
	q.push(node{st,0});
	while(!q.empty()) {
		int x=q.top().v;q.pop();
		if(vis[x]) continue;
		vis[x]=1;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,w=s[x][i].w;
			if(d1[y]>d1[x]+w) {
				d1[y]=d1[x]+w;
				if(d1[y]==0) f1[y]=y;
				else f1[y]=f1[x];
				q.push(node{y,d1[y]});
			}
		}
	}
	return ans;
}
int d2[N],f2[N];
int dij2(int st) {
	int ans=1e18;
	memset(d2,0x3f,sizeof d2);
	memset(vis,0,sizeof vis);
	d2[st]=0;
	while(!q.empty()) q.pop();
	q.push(node{st,0});
	while(!q.empty()) {
		int x=q.top().v;q.pop();
		if(vis[x]) continue;
		vis[x]=1;
		for(int i=0;i<d[x].size();i++) {
			int y=d[x][i].v,w=d[x][i].w;
			if(d2[y]>d2[x]+w) {
				d2[y]=d2[x]+w;
				if(d2[y]==0) f2[y]=y;
				else f2[y]=f2[x];				
				q.push(node{y,d2[y]});
			}
		}
	}
	return ans;
}
bool cmp(node a,node b) {
	if(a.v==b.v) return a.w<b.w;
	return a.v<b.v; 
}
bool cmp2(node a,node b) {
	return (a.v==b.v);
}
int key[N];
void work2() {
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		if(u==v) continue;
		s[u].push_back(node{v,w});
		d[v].push_back(node{u,w});
	}
	for(int i=1;i<=n;i++) {
		sort(s[i].begin(),s[i].end(),cmp);
		s[i].erase(unique(s[i].begin(),s[i].end(),cmp2),s[i].end());
		sort(d[i].begin(),d[i].end(),cmp);
		d[i].erase(unique(d[i].begin(),d[i].end(),cmp2),d[i].end());
	}
	int ans=1e18;
	for(int i=1;i<=K;i++) {
		int x=read();
		tag[x]=1;
		key[i]=x;
		s[n+1].push_back(node{x,0});
		d[n+2].push_back(node{x,0});
	}
	dij1(n+1);
	dij2(n+2);
	for(int i=1;i<=n;i++) {
		for(int j=0;j<s[i].size();j++) {
			int u=i,v=s[i][j].v,w=s[i][j].w;
			if(v>n) continue;
			if(f1[u]!=f2[v]) ans=min(ans,d1[u]+d2[v]+w);
//			ans=min(ans,d2[u]+d1[v]+w);
		}
	}
	cout<<ans;
}
signed main(){
	fil();
	n=read(),m=read(),K=read(); 
	if(n<=300) work1();
	else work2();
	return 0;
}


