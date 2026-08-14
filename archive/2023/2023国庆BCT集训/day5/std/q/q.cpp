#include<bits/stdc++.h>
using namespace std;
#define int long long
int read(){
	int x = 0; char c = getchar(); int f = 1;
	while(c < '0' || c > '9'){
		if(c == '-') f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9'){
		x = x * 10 + c - '0';
		c = getchar();
	}
	return x * f;
}
int n;
const int maxn = 200005;
struct stu{
	int to,nxt,w;
}se[maxn];
int siz[maxn],hd[maxn],cnt;
void jia(int x,int y,int z){
	se[++cnt].to = y;
	se[cnt].nxt = hd[x];
	se[cnt].w = z;
	hd[x] = cnt;
}
int ans = 0;
int rt = 1;
int akk = 1e9;
int dp[maxn];
void dfs(int x,int y){
	siz[x] = 1;
	for(int i=hd[x];i;i=se[i].nxt){
		int v = se[i].to;
		if(v == y) continue;
		dfs(v,x);
		siz[x] += siz[v];
		dp[x] = max(dp[x],siz[v]);
	}
	dp[x] = max(dp[x],n - siz[x]);
}
void dfs2(int x,int y){
	for(int i=hd[x];i;i=se[i].nxt){
		int v = se[i].to ;
		if(v == y) continue;
		dfs2(v,x);
		ans += se[i].w * 2 * min(siz[v],n - siz[v]);
	}
}
void dfs3(int x,int y){
	siz[x] = 1;
	for(int i=hd[x];i;i=se[i].nxt){
		int v = se[i].to;
		if(v == y) continue;
		dfs3(v,x);
		siz[x] += siz[v];
	}
}
signed main()
{
	//freopen("20.in","r",stdin);
	//freopen("20.out","w",stdout);
	n = read();
	int qwq = 1e9;
	for(int i=1;i<n;++i){
		int x = read(),y = read(),z = read();
		jia(x,y,z);
		jia(y,x,z);
	//	qwq = min(qwq,z);
	}
	dfs(1,0);
	//for(int i=1;i<=n;++i) printf("%lld ",siz[i]);
	dfs2(1,0);
//	printf("%lld\n",n);
	for(int i=1;i<=n;++i) if(dp[i] < dp[rt]) rt = i;
	dfs3(rt,0);
	if((dp[rt] != n/2) || (n % 2 == 1))
	{
		for(int i=hd[rt];i;i=se[i].nxt){
			qwq = min(qwq,se[i].w);
		}
	}
	else{
		for(int i=hd[rt];i;i=se[i].nxt){
			int v = se[i].to ;
			if(siz[v] == n/2)
			qwq = se[i].w;
		}
	}
	ans -= qwq;
	printf("%lld\n",ans);
}