#include <bits/stdc++.h>
#define int long long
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
	freopen("launch.in","r",stdin);
	freopen("data.out","w",stdout);
}
struct node{
	int v,w;
	bool operator < (const node b) const{
		return w>b.w;
	}
};
const int N=2e5+500;
vector<node>s[N],g[N];
int n,m;
int dis1[N],dis2[N],vis[N],val[N],d[N],ed[N],pos[N],money[N];
//struct sgt{
//	#define ls(x) (x<<1)
//	#define rs(x) (x<<1|1)
//	#define mid ((l+r)>>1)
//	void push_up(int p) {
//		t[p]=min(t[ls(p)],t[rs(p)]);
//	} 
//	int qry()
//	void upd(int )
//};
pii a[N];
signed main(){
//	fil();
	n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),l=read();
		s[u].push_back(node{v,l});g[v].push_back(node{u,l});
	}
	int t=read();
	for(int i=1;i<=t;i++) val[i]=read();
	int st=read(),sumpos=read(),sumed=read();
	
	/*dij*/
	for(int i=1;i<=n+10;i++) d[i]=1e18,vis[i]=0;
	priority_queue<node>q;
	d[st]=0;
	q.push(node{st,0});
	while(!q.empty()) {
		int x=q.top().v;q.pop();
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
	/**/
	for(int i=1;i<=sumpos;i++) {
		pos[i]=read();money[i]=read();
		dis1[i]=d[pos[i]];
	}
	for(int i=1;i<=sumed;i++) {
		ed[i]=read();
		g[n+1].push_back(node{ed[i],0});
	}
	/**/
	for(int i=1;i<=n+10;i++) d[i]=1e18,vis[i]=0;
	while(!q.empty()) q.pop();
	d[n+1]=0;
	q.push(node{n+1,0});
	while(!q.empty()) {
		int x=q.top().v;q.pop();
		if(vis[x]) continue;
		vis[x]=1;
		for(int i=0;i<g[x].size();i++) {
			int y=g[x][i].v,w=g[x][i].w;
			if(d[y]>d[x]+w) {
				d[y]=d[x]+w;
				q.push(node{y,d[y]}); 
			} 
		}
	}
	/**/
	for(int i=1;i<=sumpos;i++) {
		dis2[i]=d[pos[i]];
//		cout<<money[i]<<" "<<dis1[i]<<" "<<dis2[i]<<endl;
		a[i]=pii(money[i],dis1[i]+dis2[i]);
	}
	sort(a+1,a+1+sumpos);
	sort(val+1,val+1+t);
	int r=sumpos;
	priority_queue<int>h;
	int sum=0;
	for(int i=t;i>=1;i--) {
		while(r>=1&&a[r].fi>=val[i]) {
			h.push(-a[r].se);
			r--;
		} 
		sum+=(-h.top());h.pop();
	}
	cout<<sum<<endl;
	/*heap*/
//	
//	for(int i=1;i<=t;i++) {
//		cout<<val[i]<<" ";
//	}
	return 0;
}


