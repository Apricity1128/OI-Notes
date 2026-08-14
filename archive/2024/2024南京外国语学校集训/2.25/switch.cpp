#include <bits/stdc++.h>
#define ll long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("switch4.in","r",stdin);
//	freopen("switch3.out","w",stdout);
}
namespace sub1{
	const int N=1e5+5;
	int dfn[N],low[N],cnt,tot,n;
	il int id(int x,int c) {
		return n*c+x;
	}
	int d[N],vis[N];
	int L,R;
	vector<int>e[N*2],s[N];
	void bfs(int st,int typ) {
		queue<int>q;
		q.push(st);
		d[st]=0;
		memset(vis,0,sizeof vis);
		while(!q.empty()) {
			int x=q.front();q.pop();
			if(vis[x]) continue;
			vis[x]=1;
			if(d[x]>R) return ;
			if(d[x]>=L) {
				if(typ==0) e[id(st,0)].push_back(id(x,0));
				if(typ==1) e[id(st,0)].push_back(id(x,1));
				if(typ==2) e[id(st,1)].push_back(id(x,0));
				if(typ==3) e[id(st,1)].push_back(id(x,1));
			}
			for(int y:s[x]) {
				if(!vis[y]) d[y]=d[x]+1,q.push(y);
			}
		}
	}
	stack<int>sta;
	int ins[N],sccid[N];
	void tarjan(int x) {
		sta.push(x);
		ins[x]=1;
		dfn[x]=low[x]=++cnt;
		for(int y:e[x]) {
			if(!dfn[y]) {
				tarjan(y);
				low[x]=min(low[x],low[y]);
			}else if(!ins[y]){
				low[x]=min(low[x],dfn[y]);
			}
		}
		if(low[x]==dfn[x]) {
			tot++;
			while(!sta.empty()) {
				int t=sta.top();
				if(t==x) break;
				sta.pop();
				sccid[t]=tot;
			}
		}
	}
	void work() {
		n=read();
		int m=read();
		L=read(),R=read();
		for(int i=1;i<n;i++) {
			int u=read(),v=read();s[u].push_back(v);
			s[v].push_back(u);
		}
		for(int i=1;i<=m;i++) {
			int a=read(),typ=read();
			bfs(a,typ);
		}
		for(int i=1;i<=2*n;i++) if(!dfn[i]) tarjan(i);
		for(int i=1;i<=n;i++) {
			if(sccid[i]==sccid[i+n]) {
				puts("NO");
				return ;
			}
		}
		puts("YES");
	}
}
int main(){
	fil();
	sub1::work();
	return 0;
}

