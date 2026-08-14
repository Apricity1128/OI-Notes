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
const int N=1e5+5;
struct node{
	int v,w;
	bool operator < (node b) const{
		return w>b.w;
	}
};struct E{
	int u,v,w;
}e[N];
int dis[N],vis[N];
int n,p,k;vector<node>s[N];
int dij(int st) {
	priority_queue<node>q;
	memset(dis,0x3f,sizeof dis);
	memset(vis,0,sizeof vis);
	dis[st]=0;
	q.push(node{st,0});
	while(!q.empty()) {
		int x=q.top().v;q.pop();
		if(vis[x]) continue;
		vis[x]=1;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,w=s[x][i].w;
			if(dis[y]>dis[x]+w) {
				dis[y]=dis[x]+w;
				q.push(node{y,dis[y]});
			}
		}
	}
	return dis[n];
}
bool check(int mid) {
	for(int i=1;i<=n;i++ ) s[i].clear();
 	for(int i=1;i<=p;i++) {
		if(e[i].w>mid) s[e[i].u].push_back(node{e[i].v,1}),s[e[i].v].push_back(node{e[i].u,1});
		else  s[e[i].u].push_back(node{e[i].v,0}),s[e[i].v].push_back(node{e[i].u,0});
	}
	if(dij(1)<=k) return 1;
	return 0;
}
int main(){
//	fil();
	n=read(),p=read(),k=read();
	for(int i=1;i<=p;i++) {
		int u=read(),v=read(),w=read();
		e[i]=E{u,v,w};
	}
	int l=1,r=1000000,res=-1;
	while(l<=r) {
		int mid=l+r>>1;
		if(check(mid)) {
			res=mid;
			r=mid-1;
		}else{
			l=mid+1;
		}
	}
	cout<<res<<endl;
	return 0;
}

