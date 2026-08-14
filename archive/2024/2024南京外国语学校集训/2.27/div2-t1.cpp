#include <bits/stdc++.h>
#define ll long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("tiger.in","r",stdin);
//	freopen("tiger.out","w",stdout);
}
const int N=1e6+555;
struct node{
	int v,w;
	bool operator < (node b) const{
		return w>b.w;
	}
};
vector<node>s[N];
int d1[N],vis[N],d2[N],inq[N];
//priority_queue<int>q;
queue<int>q;
void spfa(int st) {
	while(!q.empty()) {
		int x=q.front();q.pop();
		inq[x]=0;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,w=s[x][i].w;
			if(d1[y]>d2[x]+w) {
				d2[y]=d1[y];
				d1[y]=d2[x]+w;
				if(!inq[y]) q.push(y),inq[y]=1;
			}else{
				if(d2[y]>d2[x]+w) 	if(!inq[y]) q.push(y),inq[y]=1;
				d2[y]=min(d2[y],d2[x]+w);
			}
		}
	}
}
namespace dij{
	priority_queue<node>q; 
void dij() {
	while(!q.empty()) {
		int x=q.top().v;q.pop();
		if(vis[x]) continue;
		vis[x]=1;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,w=s[x][i].w;
			if(d1[y]>d2[x]+w) {
				d2[y]=d1[y];
				d1[y]=d2[x]+w;
			}else{
				d2[y]=min(d2[y],d2[x]+w);	
			}
			q.push(node{y,d2[y]});
		}
	}
} 
}	

int main(){
	fil();
	int n=read(),m=read();
	int k=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		u++,v++;
		s[u].push_back(node{v,w});
		s[v].push_back(node{u,w});
	}
	memset(d1,0x3f,sizeof d1);
	memset(d2,0x3f,sizeof d2);	
	for(int i=1;i<=k;i++) {
		int c=read()+1;
		inq[c]=1;
		q.push(c);
		d1[c]=d2[c]=0;
	}
	spfa(1);
	cout<<d2[1]<<endl;
	return 0;
}

