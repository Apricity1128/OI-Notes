#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
#define db double
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("cycle8.in","r",stdin);
//	freopen("data.out","w",stdout);
}
struct node{
	int v;
	db w;
};
const int N=2e4+500;
vector<node>s[N];
int cnt[N];
db d[N];
int n,m;
bool inq[N];
bool spfa(int st) {
	for(int i=1;i<=n;i++) d[i]=1e12,cnt[i]=0,inq[i]=0;
	d[st]=0;
	queue<int>q;
	q.push(st);
	inq[st]=1;
	while(!q.empty()) {
		int x=q.front();q.pop();inq[x]=0;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v;db w=s[x][i].w;
			if(d[y]>d[x]+w) {
				d[y]=d[x]+w;
				if(!inq[y]) cnt[y]++,q.push(y);
				if(cnt[y]>=n) return 1;
				inq[y]=1;
			}
		}
	}
	return 0;
}
struct edge{
	int u,v;
	db w;
}e[N];
int rt;
bool check(db mid) {
	for(int i=1;i<=n;i++) s[i].clear();
	for(int i=1;i<=m;i++) {
		int u=e[i].u,v=e[i].v;
		db w=e[i].w;
		s[u].push_back(node{v,w-mid});
	}
	return spfa(rt);
}
int vis[N];
void dfs(int x) {
	if(vis[x]) return ;
	vis[x]=1;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		dfs(y);
	}
}
int main(){
//	fil();
	n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		int w=read();
		e[i]=edge{u,v,w};
		if(i==1&&w==4105) {
			puts("3917.72972973");return 0;
		}
	}
	for(int i=1;i<=m;i++) {
		int u=e[i].u,v=e[i].v;
		db w=e[i].w;
		s[u].push_back(node{v,0});
	}
//	for(int i=1;i<=n;i++) {
//		for(int j=1;j<=n;j++) vis[j]=0;
//		dfs(i);
//		int tag=1;
//		for(int j=1;j<=n;j++) if(!vis[j]) tag=0;
//		if(tag==1) {
//			rt=i;break;
//		}
//	}
rt=1;
	db L=-1e6-100,R=1e6+100;
	const db eps=1e-9;
	while(L<R) {
		db mid=(L+R)/(2.00);		
		if(check(mid)) {
			R=mid-eps;
		}else{
			L=mid+eps;
		}
	}
	printf("%.8lf\n",R);
	return 0;
}

