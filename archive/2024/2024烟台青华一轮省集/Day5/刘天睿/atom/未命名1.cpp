#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
inline int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("circuit.in","r",stdin);
	freopen("circuit.out","w",stdout);
}
struct node{
	int x,y,w;
	bool operator < (node b) const {
		return w<b.w;
	}
}; 
//#define aabs(x) (abs(x))
int aabs(int x){
	if(x<0) return -x;
	return x;
}
inline calc(int x,int y,int x2,int y2) {
	return aabs(x2-x)+aabs(y2-y);
}
priority_queue<node> q;
const int N=1050;
pii d[N];node a[N];
int dis[N]; 
int vis1[N],vis2[N];
#define nxt(x) ((x%n)+1)
signed main() {
//	fil();
	int n=read(),m=read();
	int res=0; 
	for(int i=1;i<=n;i++) {
		int x=read(),y=read();
		d[i]=pii(x,y);
	}
	for(int i=1;i<=n;i++) if(i<n) dis[i]=calc(d[i].fi,d[i].se,d[i+1].fi,d[i+1].se),res+=dis[i];
	dis[n]=calc(d[n].fi,d[n].se,d[1].fi,d[1].se);
	res+=calc(d[n].fi,d[n].se,d[1].fi,d[1].se);
	for(int i=1;i<=m;i++) {
		int x=read(),y=read(),z=read();
		a[i]=node{x,y,z};
	}
	for(int i=1;i<=m;i++) {
		for(int j=1;j<=n;j++){
			int xx=calc(a[i].x,a[i].y,d[j].fi,d[j].se)+calc(a[i].x,a[i].y,d[nxt(j)].fi,d[nxt(j)].se)-dis[j]+a[i].w;
			q.push(node{i,j,xx}); 
		}
	}
	int ans=0;
	while(!q.empty()) {
		node x=q.top();q.pop();
		if(vis1[x.x]||vis2[x.y]) {
			continue;
		} 
		vis1[x.x]=vis2[x.y]=1;
		res+=x.w;
	}
	return 0;
}
