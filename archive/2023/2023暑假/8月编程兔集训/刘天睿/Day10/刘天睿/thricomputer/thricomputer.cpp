#include <bits/stdc++.h>
using namespace std;
const int N=1e7+100,M=1e7+100;
void fil(){
	freopen("thricomputer.in","r",stdin);
	freopen("thricomputer.out","w",stdout);
}
int read(){
	int h=0;char c=getchar();
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
struct Edge { int v,w,nxt; };
Edge e[M];
int head[N],cnt=0;
inline void add(int u,int v,int w) {
    e[++cnt].v=v;
    e[cnt].w=w;
    e[cnt].nxt=head[u];
    head[u]=cnt;
}
int n,m;
bool vis[N];
int d[N];
deque<int>q;
void dij(){
	memset(d,0x3f,sizeof d);
	q.push_back(1);
	d[1]=0;
	while(!q.empty()){
		int x=q.front();q.pop_front();
		if(vis[x]) continue;
		vis[x]=1;
		if(x==n) {
			return ;
		}
		for(int j=head[x];j;j=e[j].nxt){
			int y=e[j].v,w=e[j].w;
			if(d[x]+w<=d[y]) {
				d[y]=d[x]+w;
				if(w==0) {
					q.push_front(y);
				}else{
					q.push_back(y);
				}
			}
		}
	}
}
int main(){
	fil();
	n=read(),m=read();
	int u,v,w;
	int cntt=m;
	for(int i=1;i<=m;i++) {
		u=read(),v=read(),w=read();
		if(w==2) {
			int x=++cntt;	
			add(u,x,1);
			add(x,v,1);
		}else{
			add(u,v,w);
		}
	}
	dij();
	cout<<d[n];
	return 0;
}
