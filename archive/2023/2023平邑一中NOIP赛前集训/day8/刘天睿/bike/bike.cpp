#include <bits/stdc++.h>
#define ll long long
#define db double
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("bike.in","r",stdin);
	freopen("bike.out","w",stdout);
}
struct node{
	int v,w;
	bool operator < (node a)const {
		return w>a.w;
	}
};
const db eps=1e-12;
const int N=1e5+100;
int n,m,k;
db x,y;	vector<node>s[N];
struct W1{
	priority_queue<node>q;
	int d[N];
	bool vis[N];
	int bik[N];
	int dij(int st){
		memset(d,0x3f,sizeof d);
		d[1]=0;
		q.push(node{1,0});
		while(!q.empty()) {
			int x=q.top().v;q.pop();
			if(vis[x]) continue;
			vis[x]=1;
			if(x==n) return d[n];
			for(int i=0;i<s[x].size();i++) {
				int y=s[x][i].v,w=s[x][i].w;
				if(d[y]>d[x]+w){
					d[y]=d[x]+w;
					q.push(node{y,d[y]});
				}
			}
		}
		return d[n];
	} 	
}w1;
int ask1[N],ask2[N];
struct W2{
	bool m1;
	int h[N];
	struct node2{
		int v;
		db dis;
		bool operator < (node2 a) const{
			return dis-a.dis>eps;
		}
	};
	priority_queue<node2> q;
	int vis[N];
	db dis[N];
	void dij(int st){
		for(int i=1;i<=n;i++) dis[i]=1e18,vis[i]=0;
		dis[st]=0.0;
		q.push({st,0.0});
		while(!q.empty()){
			int u=q.top().v; q.pop();
			if(vis[u]) continue ;
			vis[u]=1;
			for(int i=0;i<s[u].size();i++) {
				int v=s[u][i].v,w=s[u][i].w;
				if(dis[v]-(dis[u]+w)>eps){
					dis[v]=dis[u]+w;
					q.push({v,dis[v]});
				}
			}
		}
	}
	db ans=1e18;
	bool m2;
	void work2() {
		dij(1);
		ans=dis[n]/x;
		for(int i=1;i<=k;i++){
			int a=ask1[i],p=ask2[i];
			db pp=(db)p/100.0;
			dij(a);
			ans=min(ans,dis[1]/x+dis[n]/y*(1.0-pp)+dis[n]/x*pp);
		}
		printf("%.9lf\n",ans);
		return ;
	}
}W;
int main(){
	fil();
	n=read(),m=read(),k=read(),x=read(),y=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),l=read();
		s[u].push_back(node{v,l});
		s[v].push_back(node{u,l});		
	}
	int sval=0;
	for(int i=1;i<=k;i++) {
		int x=read(),val=read();
		sval+=val;
		ask1[i]=x;
		ask2[i]=val;
		w1.bik[x]=val;
	}
	if(x==y||sval==0) {
		db c=w1.dij(1);
//		cout<<c<<endl;
		printf("%.9lf\n",(c/x));
		return 0;
	}
	W.work2();
	return 0;
}
