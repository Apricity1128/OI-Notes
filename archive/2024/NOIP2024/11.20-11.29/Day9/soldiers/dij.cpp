#include <bits/stdc++.h>
#define int __int128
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
struct node{
	int v,w;
	bool operator < (const node b) const{
		return w>b.w;		
	}
};
const int N=5e5+500;
struct edge{
	int u,v,w;
}e[N*2];
const int mod=998244353;
int d1[N],d2[N],f1[N],f2[N],vis[N];
vector<node>s[N];
void tarjan() {
	
}
signed main(){
	//fil();
	int n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();int w=read();
		s[u].push_back(node{v,w});s[v].push_back(node{u,w});
		e[i]=edge{u,v,w};
	}
	priority_queue<node>q;q.push(node{1,0});
	memset(d1,0x7f,sizeof d1);
	d1[1]=0;f1[1]=1;
	while(!q.empty()) {
		int x=q.top().v;q.pop();
		if(vis[x]) continue;
		vis[x]=1;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,w=s[x][i].w;
			if(d1[y]>d1[x]+w) {
				d1[y]=d1[x]+w;
				f1[y]=f1[x];
				q.push(node{y,d1[y]});
			}else if(d1[y]==d1[x]+w){
				(f1[y]+=f1[x])%mod;
			}
		}
	}
	while(!q.empty()) q.pop();
	q.push(node{n,0});
	memset(vis,0,sizeof vis);
	memset(d2,0x7f,sizeof d2);
	d2[n]=0,f2[n]=1;
	while(!q.empty()) {
		int x=q.top().v;q.pop();
		if(vis[x]) continue;
		vis[x]=1;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,w=s[x][i].w;
			if(d2[y]>d2[x]+w) {
				d2[y]=d2[x]+w;
				f2[y]=f2[x];q.push(node{y,d2[y]
				});
			}else if(d2[y]==d2[x]+w){
				(f2[y]+=f2[x])%mod;
			}
		}
	}
//	cout<<d1[n]<<" "<<f1[n]<<"\n";
	for(int i=1;i<=m;i++) {
		int u=e[i].u,v=e[i].v,w=e[i].w;
		if(d1[u]+d2[v]+w!=d1[n]&&d1[v]+d2[u]+w!=d1[n])cout<<"No\n";//距离不相等
		else
		{
			if(((d1[u]+d2[v]+w==d1[n])&&(f1[u]*f2[v]%mod==f1[n]))||((d1[v]+d2[u]+w==d1[n])&&(f1[v]*f2[u]%mod==f1[n])))cout<<"Yes\n";
			else cout<<"No\n";
		}
	}
	return 0;
}
/*
4 4
1 2 3
2 4 1
2 3 1
1 3 1
*/