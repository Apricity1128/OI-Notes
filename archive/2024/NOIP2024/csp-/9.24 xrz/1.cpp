#include <bits/stdc++.h>
#define ll long long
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
const int N=2e5+500;
int w[N],f[N],d,dfn[N],low[N],tot,fa[N],q[N];
vector<int>s[N];
void work(int u,int v) {
	int len=1;w[1]=f[u];
	for(int i=v;i!=u;i=fa[i]) w[++len]=f[i];
	for(int i=1;i<=len;i++) w[i+len]=w[i];
	int head=0,tail=0;q[0]=1;
	for(int i=2;i<=len*2;i++) {
		while(head<=tail&&i-q[head]>len/2) head++;
		d=max(d,w[i]+i+w[q[head]]-q[head]);
		while(head<=tail&&w[q[tail]]-q[tail]<w[i]-i) tail--;
		q[++tail]=i;
	}
	for(int i=2;i<=len;i++) f[u]=max(f[u],w[i]+min(i-1,len-i+1));
	return ;
}
void tarjan(int u,int ff) {
	dfn[u]=low[u]=++tot;
	for(int v:s[u]) {
		if(v==ff) continue;
		if(!dfn[v]) fa[v]=u,tarjan(v,u),low[u]=min(low[u],low[v]);
		else low[u]=min(low[u],dfn[v]);
		if(low[v]>dfn[u]) {
			d=max(d,f[u]+f[v]+1);
			f[u]=max(f[u],f[v]+1);
		}
	}
	for(int v:s[u]) {
		if(v!=ff&&dfn[v]>dfn[u]&&fa[v]!=u) work(u,v);
	}
}
int main(){
//	fil();
	int n=read(),m=read();
	for(int i=1;i<=m;i++) {
		int k=read(),u=read();
		for(int j=2;j<=k;j++) {
			int v=read();s[u].push_back(v);s[v].push_back(u);
			u=v;
		}
	}
	tarjan(1,0);cout<<d<<endl;
	return 0;
}

