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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
int n,m;
const int N=2e5+500;
struct node{
	int v,w;
};
struct edge{
	int u,v,w;
}e[N];
vector<node>s[N];
int col[N];
int tag=0;
void dfs(int x) {
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(!col[y]) col[y]=3-col[x],dfs(y);
		if(col[y]==col[x]) return tag=1,void();
	}
}
bool check(int mid) {
	for(int i=1;i<=n;i++) s[i].clear();
	for(int i=1;i<=m;i++) {
		int u=e[i].u,v=e[i].v,w=e[i].w;
		if(w<mid) s[u].push_back(node{v,w}),s[v].push_back(node{u,w});
	}
	tag=0;
	for(int i=1;i<=n;i++) col[i]=0;
//	col[1]=1;dfs(1);
	for(int i=1;i<=n;i++) if(!col[i]) col[i]=1,dfs(i);
	if(tag==1) return 0;
	for(int i=1;i<=n;i++) {
		sort(s[i].begin(),s[i].end(),[](node x,node y) {
			return x.w<y.w;
		});
		if(s[i].size()<=1) continue;
		if(s[i][0].w+s[i][1].w<mid) return 0; 
	}
	return 1;
}
signed main(){
//	fil();
	n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int u=read(),v=read(),w=read();e[i]=edge{u,v,w};
		s[u].push_back(node{v,w});s[v].push_back(node{u,w});
	} 
	int l=0,r=INT_MAX,res=-1,mid;
	while(l<=r) {
		mid=(l+r)/2ll;
		if(check(mid)) {
			res=mid;
			l=mid+1;
		} else r=mid-1;
	}
	cout<<res<<endl; 
	return 0;
}

