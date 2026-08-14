#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
int n,m;
int dp[55][11000];//用 i 个 >L ，结果 %v0=j ，最小 \sum v
const int N=11000;
struct node{
	int v,w;
	bool operator < (node a) const{
		return w>a.w;
	}
};
vector<node>s[N];
int vis[N],d[N];
void dij(){
	priority_queue<node>q;
	memset(d,0x3f,sizeof d);
	d[0]=0;
	q.push(node{0,0});
	while(!q.empty()) {
		node x=q.top();q.pop();
		int u=x.v;
		if(vis[u]) continue;
		vis[u]=1;
		for(int i=0;i<s[u].size();i++) {
			int v=s[u][i].v,w=s[u][i].w;
			if(d[v]>d[u]+w) {
				d[v]=d[u]+w;
				q.push(node{v,d[v]});
			}
		}
	}
}
int v[N];
signed main(){
	freopen("bag.in","r",stdin);
	freopen("bag.out","w",stdout);
	n=read(),m=read();
	for(int i=0;i<n;i++) v[i]=read();
	sort(v,v+n);
	int L=read(),c=read(),pos=0;
	for(int i=0;i<n;i++) {
		if(v[i]>=L) {
			pos=i;
			break;
		};
		for(int j=0;j<v[0];j++) {
			s[j].push_back(node{(j+v[i])%v[0],v[i]});
		}
	}
//	if(pos==0) {
//		puts("No");
//		return ; 
//	}	
	dij();
	memset(dp,0x3f,sizeof dp);
	for(int i=0;i<v[0];i++) dp[0][i]=d[i];
	for(int i=0;i<=c;i++) {
		for(int j=0;j<v[0];j++) {
			for(int k=pos;k<n;k++) {
				dp[i+1][(j+v[k])%v[0]]=min(dp[i+1][(j+v[k])%v[0]],dp[i][j]+v[k]);
			}
		}
	}
	for(int i=1;i<=m;i++) {
		int w=read(),tag=0;
		for(int j=0;j<=c;j++) {
//			cout<<dp[j][w%v[0]]<<endl;
			if(dp[j][w%v[0]]<=w) {
				puts("Yes");
				tag=1;
				break;
			}
		}
		if(!tag) puts("No");
	}
	return 0;
}

