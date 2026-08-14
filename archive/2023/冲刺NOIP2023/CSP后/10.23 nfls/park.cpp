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
	freopen("park.in","r",stdin);
	freopen("park.out","w",stdout);
}
const int N=1e5+100;
struct node{
	int v,w,id;
	bool operator < (node a) const{
		return w>a.w;
	}
};
node dis[N];
vector<node>s[N];
int d[N],vis[N];
priority_queue<node>q;
void dij(){
	memset(d,0x3f,sizeof d);
	q.push(node{1,0});
	d[1]=0;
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
}
bool cmp(node a,node b){
	return a.w<b.w;
}
int cnt=1;
bool t[N];
signed main(){	
//	fil();
	int n=read(),m=read(),c=read(),W=0;
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		s[u].push_back(node{v,w,++cnt});
		s[v].push_back(node{u,w,++cnt});
		W+=w;
	}
	dij();
	for(int i=1;i<=n;i++) {
		dis[i]=node{i,d[i]};
	}
	sort(dis+1,dis+1+n,cmp);
	int x=0;
	int ans=W;
	for(int i=1;i<=n;i++) {
		x=dis[i].w*c;
		for(int j=0;j<s[dis[i].v].size();j++){
			t[s[dis[i].v][j].id]++;
			if(t[s[dis[i].v][j].id]&&t[s[dis[i].v][j].id^1]) {
				W-=s[dis[i].v][j].w;
			}
		}
		ans=min(ans,x+W);
	}
	cout<<ans;
	//fil();
	return 0;
}

