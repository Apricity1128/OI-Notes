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
#define reaD read
const int N=4e4+100,inf=1.5e9+7;
int n,m;
struct node{
	int v,w;
};
vector<node>s[N];
int siz[N],mx[N],dd[N],dis[N],sum,rt;
const int M=1e7+100;
bool vis[N],tf[M],ret[N];
void calc_siz(int x,int fa,int sum) {
	siz[x]=1;mx[x]=0;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa||vis[y]) continue;
		calc_siz(y,x,sum);
		siz[x]+=siz[y];mx[x]=max(mx[x],siz[y]);
	}
	mx[x]=max(mx[x],sum-siz[x]);
	if(mx[x]<mx[rt]) rt=x;
} 
int cnt;
void calc_dis(int x,int fa) {
	dd[++cnt]=dis[x];
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa||vis[y]) continue;
		dis[y]=dis[x]+w;
		calc_dis(y,x);
	}
}
int q[N];
void dfz(int x,int fa) {
	queue<int>tag;
	vis[x]=1;tf[0]=1;tag.push(0);
	for(int i=0;i<s[x].size();i++) {
		cnt=0;
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa||vis[y]) continue;
		dis[y]=w;
		calc_dis(y,x);
		for(int j=1;j<=m;j++) {
			for(int k=1;k<=cnt;k++) {
				if(q[j]-dd[k]>=0) ret[j]|=tf[q[j]-dd[k]];
			}
		}
		for(int k=1;k<=cnt;k++) if(dd[k]<M-100) tf[dd[k]]=1,tag.push(dd[k]);
	}
	while(!tag.empty()) tf[tag.front()]=0,tag.pop();
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;if(y==fa||vis[y]) continue;
		int sum=siz[y];
		rt=0;
		mx[rt]=inf;
		calc_siz(y,x,sum);
		calc_siz(rt,x,sum);
		dfz(rt,x);
	}
}

signed main(){
	//fil();
	n=reaD(),m=reaD();
	for(int i=1;i<=n-1;i++) {
		int u=read(),v=read(),w=read();s[u].push_back(node{v,w
		});s[v].push_back(node{u,w
		});
	}
	for(int i=1;i<=m;i++) {
		q[i]=read();
	}
	mx[0]=inf;
	calc_siz(1,0,n);
	calc_siz(rt,0,n);
	dfz(rt,0);
	for(int i=1;i<=m;i++) {
		if(ret[i])      printf("AYE\n");
		else printf("NAY\n");
	}
	return 0;
}
