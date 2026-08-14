#include<bits/stdc++.h>
#define int long long
using namespace std;
inline int read(){
	int x=0,y=1;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-')y=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*y;
}
const int N=3000005;
int n,m;
int frt[N],lst[N],nxt[N],to[N],cnt;
int dfn[N],low[N],dep,rd[N],bl[N];
int num[N],tk[N],top;
bool vis[N];
void add(int u,int v){
	cnt++;
	nxt[cnt]=frt[u];
	to[cnt]=v;
	rd[v]++;
	lst[frt[u]]=cnt;
	frt[u]=cnt;
	return;
}
void tarjan(int u){
	dfn[u]=low[u]=++dep;
	tk[++top]=u;
	for(int i=frt[u];i;i=nxt[i]){
		int v=to[i];
		if(vis[v])continue;
		if(!dfn[v])tarjan(v);
		low[u]=min(low[u],low[v]); 
	}
	if(dfn[u]==low[u]){
		while(tk[top]!=u){
			int v=tk[top];
			bl[v]=u;
			num[u]++;
			vis[v]=1;
			top--;
		}
		num[u]++,top--; 
		bl[u]=u,vis[u]=1;
	}
	return; 
}
void delet(int u,int i){
	rd[to[i]]--;
	if(i==frt[u])frt[u]=nxt[i];
	else nxt[lst[i]]=nxt[i];
	return;
}
int ans,que[N],tail,head,f[N],a[N];
void solve(){
	cnt=ans=tail=0,head=1,dep=top=0;
	n=read(),m=read();
	for(int i=1;i<=n;i++)tk[i]=num[i]=rd[i]=bl[i]=que[i]=f[i]=a[i]=frt[i]=dfn[i]=low[i]=0;
	for(int i=1;i<=n;i++)vis[i]=0;
	for(int i=1;i<=n;i++)a[i]=read();
	for(int i=1;i<=m;i++){
		int u=read(),v=read();
		add(u,v);
	}
	lst[0]=nxt[0]=0;
	for(int i=1;i<=n;i++)
		if(!dfn[i])tarjan(i);
	for(int u=1;u<=n;u++){
		for(int i=frt[u];i;i=nxt[i]){
			int v=to[i];
			if(bl[u]==u&&bl[v]==v)continue;
			delet(u,i);
			if(bl[u]!=bl[v])add(bl[u],bl[v]);
		}
		if(u!=bl[u])a[bl[u]]+=a[u],a[u]=0;
	}
	for(int i=1;i<=n;i++)if(!rd[i]&&bl[i]==i)que[++tail]=i;
	while(head<=tail){
		int u=que[head];
		f[u]+=a[u],head++;
		ans=max(ans,f[u]);
		for(int i=frt[u];i;i=nxt[i]){
			int v=to[i];
			f[v]=max(f[v],f[u]);
			rd[v]--;
			if(!rd[v])que[++tail]=v;
		}
	}
	printf("%lld\n",ans);
	return;
}
signed main(){
	freopen("mineral.in","r",stdin);
	freopen("mineral.out","w",stdout);
	solve();
	return 0;
}
