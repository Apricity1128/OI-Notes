#include <bits/stdc++.h>
using namespace std;
int read() {
	char c=getchar();int h=0,tag=(c=='-'?-1:1);
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("4.in","r",stdin);
//	freopen("graph.out","w",stdout);
}
struct node{
	int v,w;
	bool operator < (const node a) const{
		return w>a.w;
	}
};
const int N=1e5+100;
priority_queue<node>q;
int d[5][N];
const int inf=1e9;
int n,m;
int vis[N];
vector<node>s[N];
void dij(int id) {
	for(int i=1;i<=n;i++) d[id][i]=inf;
	memset(vis,0,sizeof vis);
	while(!q.empty()) q.pop();
	q.push(node{id,0});
	d[id][id]=0;
	while(!q.empty()) {
		int x=q.top().v;q.pop();
		if(vis[x]) continue;
		vis[x]=1;
		for(int i=0;i<s[x].size();i++) {
			int y=s[x][i].v,w=s[x][i].w;
			if(d[id][y]>d[id][x]+w) {
				d[id][y]=d[id][x]+w;
				q.push(node{y,d[id][y]});
			}
		}
	}
}
void work1() {
	dij(1),dij(2),dij(3);
	int tot=n;
	for(int i=1;i<=n;i++) {
		for(int j=1;j<=n;j++) {
			if(j==i) continue;
			if(d[1][j]<=d[1][i]&&d[2][j]<=d[2][i]&&d[3][j]<=d[3][i]) {
				if(d[1][j]<d[1][i]||d[2][j]<d[2][i]||d[3][j]<d[3][i]) {
					tot--;
					break;
				}
			}
		}
	}
	cout<<tot<<endl;
}
int f[N]; 
void pre_dfs(int x,int fa){
//	cout<<x<<endl;
	f[x]=fa;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(y==fa) continue;
		pre_dfs(y,x);
	}
}
int tag[N];
void work2() {
	pre_dfs(1,0);
	int x=2;
	tag[1]=tag[2]=tag[3]=1;
	while(x!=1) {
		tag[x]=1;
		x=f[x];
	}
	x=3;
	while(x!=1&&x!=0) {
		tag[x]=1;
		x=f[x];
	}
	int cnt=0;
	for(int i=1;i<=n;i++) if(tag[i]) ++cnt;
	cout<<cnt<<endl;
	return ;
}
struct P{
	int id,val;
};
bool cmp2(int a,int b) {
	if(d[2][a]==d[2][b]) return d[3][a]<d[3][b];
	return d[2][a]<d[2][b]; 
}
int ss[N];
void work3() {  //v1 10:08 
//cout<<"?";
	dij(2),dij(3);
	for(int i=1;i<=n;i++) {
		ss[i]=i;
	}
	int tot=n;
	sort(ss+1,ss+1+n,cmp2);
	int minn1=inf,minn2=inf;
	for(int i=1;i<=n;i++) {
		int x=ss[i];
		if(d[2][x]!=d[2][ss[i-1]]) {
			minn1=min(minn1,minn2);
			minn2=inf;
		}
		if(d[3][x]>=minn1||d[3][x]>minn2) {
			tag[x]=1;//cai
			if(x>=4) tot--;
		}
		minn2=min(minn2,d[3][x]);
	}
	cout<<tot<<endl;
}
int main() {
//	fil();
	n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();
		s[u].push_back(node{v,w});
		s[v].push_back(node{u,w});
	}
	for(int i=1;i<=n;i++) {
		sort(s[i].begin(),s[i].end());
		s[i].erase(unique(s[i].begin(),s[i].end()),s[i].end());
	}
//	work1();
	if(m==n-1) {
		work2();
	} else if(s[1].size()==1&&s[1][0].v==2) {
		work3();
	} else {
		work1();
	}
	return 0;
}
/*

*/
