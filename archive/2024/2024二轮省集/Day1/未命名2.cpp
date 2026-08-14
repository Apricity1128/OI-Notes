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
	freopen("tree1.in","r",stdin);
	freopen("tree.out","w",stdout);
}
const int N=1e6+5;
vector<int>s[N];
int bfn[N],f[N],dep[N],pre_g[N][31][2],pre[N],v[N];
vector<int>d[N];
void dfs(int x,int fa) {
	for(int i=0;i<31;i++) {
		if((v[x]&(1<<i))==0) pre_g[x][i][0]++;
		else pre_g[x][i][1]++;
	}
	dep[x]=dep[fa]+1;
	f[x]=fa;
	d[dep[x]].push_back(x);
	for(int y:s[x]) {
		if(y==f[x]) continue;
		dfs(y,x);
		for(int i=0;i<31;i++) for(int t=0;t<2;t++) pre_g[x][i][t]+=pre_g[y][i][t];
	}
}
void bfs() {
	queue<int>q;
	q.push(1);
	int cnt=0;
	while(!q.empty()) {
		int x=q.front();q.pop();
		bfn[x]=++cnt;
		for(int y:s[x]) {
			if(y==f[x]) continue;
			q.push(y);
		}
	}
}
int dp[N][21],h[N][21];
bool cmp(int a,int b) {
	return bfn[a]<bfn[b];
}
int n;
int query(int x,int k) {
	int t=x,ans=0,_k=k;
	for(int i=20;i>=0;i--) {
		int y=h[x][i];
		if(k>=(1<<i)) ans+=dp[x][i],k-=(1<<i), x=h[x][i];//(g[x][tot][1]-g[y][tot][1])*(1<<tot)+(g[x][tot][0]-g[y][tot][0])*(1<<tot),x=h[x][i],k-=(1<<i),tot+=i; 
	}
	int y=x;
	x=t;
	k=_k; 
	for(int i=20;i>=0;i--) {
		if(k>=(1<<i)) x=h[x][i],ans+=((pre_g[x][i][0]-pre_g[y][i][0])*(1<<i)-(pre_g[x][i][1]-pre_g[y][i][1])*(1<<i)),k-=(1<<i);
	}
	return ans;
} 
signed main(){
//	fil();
	n=read();
	for(int i=1;i<=n;i++) v[i]=read();
	for(int i=2;i<=n;i++) {
		int x=read();s[x].push_back(i);s[i].push_back(x);		
	}
	dfs(1,0);bfs();
		
	for(int i=2;i<=n;i++) {
		sort(s[i].begin(),s[i].end(),cmp);
		if(s[i].size()==1) h[i][0]=0;
		else h[i][0]=s[i].back();
	}
	for(int i=1;i<=n;i++) {
		for(int j=0;j<d[i].size();j++) {
			if(j==0) dp[d[i][j]][0]=v[d[i][j]],pre[d[i][j]]=0;
			else dp[d[i][j]][0]=dp[d[i][j-1]][0]+v[d[i][j]],pre[d[i][j]]=d[i][j-1],h[d[i][j]][0]=((bfn[h[d[i][j]][0]]<bfn[h[d[i][j-1]][0]])?h[d[i][j-1]][0]:h[d[i][j]][0]);//max(,);
			int x=d[i][j];
			for(int k=0;k<20;k++) {
				for(int t=0;t<2;t++)
				if(j==0) pre_g[x][k][t]=pre_g[x][k][t];
				else pre_g[x][k][t]+=pre_g[d[i][j-1]][k][t];
			}
		}
	}

	for(int j=0;j<20;j++) {
		for(int x=1;x<=n;x++) {
			h[x][j+1]=h[h[x][j]][j];
		}
	}
	for(int i=1;i<=n;i++) {
		for(int j=0;j<d[i].size();j++) {
			for(int k=0;k<20;k++) {
				int x=d[i][j];
				if(j==0) h[x][k]=h[x][k];
				else {
					if(bfn[h[x][k]]<bfn[h[d[i][j-1]][k]]) h[x][k]=h[d[i][j-1]][k];
				}
			}
		}
	}
	for(int j=0;j<20;j++) {
		for(int x=1;x<=n;x++) {
			int y=h[x][j];
			dp[x][j+1]=dp[x][j]+dp[y][j]-(pre_g[y][j][1]-pre_g[h[y][j]][j][1])*(1<<j)+(pre_g[y][j][0]-pre_g[h[y][j]][j][0])*(1<<j);
		}
	}
	int Q=read();
	while(Q--) {
		int x=read(),k=read()+1,ans=0;int t1=x,t2=k;
		printf("%lld\n",query(x,k)-query(pre[x],k));
		int tot=0;//
//		for(int i=21;i>=0;i--) {
//			int y=h[x][i];
//			if(k>=(1<<i)) ans+=dp[x][i]-(g[x][tot][1]-g[y][tot][1])*(1<<tot)+(g[x][tot][0]-g[y][tot][0])*(1<<tot),x=h[x][i],k-=(1<<i),tot+=i; 
//		}
//		x=pre[t1],k=t2;
//		tot=0;
//		if(x!=0) 
//		for(int i=21;i>=0;i--) {
//			int y=h[x][i];
//			if(k>=(1<<i)) ans-=dp[x][i]-(g[x][tot][1]-g[y][tot][1])*(1<<tot)+(g[x][tot][0]-g[y][tot][0])*(1<<tot),x=h[x][i],k-=(1<<i),tot+=i; 
//		}
//		printf("%lld ",ans);
//		if(t2==2) {
//			x=t1;
//			int anss=v[x];
//			for(int y:s[x]) {
//				if(y==f[x]) continue;
//				anss+=(v[y]^1); 
//			}
//		}
//		printf("\n");
	}
	return 0;
}
/*
10
9 3 0 7 4 8 8 7 2 5
1 1 2 2 3 6 6 8 7
1
2 1
*/

/*

*/
