#include <bits/stdc++.h>
using namespace std;
const int N=5e5+10,M=1e6+100;
vector<int>ans[N];
int n,m;
int read(){
	int h=0;char c=getchar();
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
int cut2[M];
void fil(){
	freopen("exam.in","r",stdin);
	freopen("exam.out","w",stdout);
}

int s[M],top,dcc,low[N],dfn[N],idx,tot,cut[M];
int cnt=1,fir[N],nxt[M],to[M];
inline void add(int u, int v) {
	to[++cnt] = v;
	nxt[cnt] = fir[u];
	fir[u] = cnt;
}
struct node{
	int to,nxt;
}e[M];
int head[N];
int cnt22=1;
void ADD(int u,int v){
	e[++cnt22].to=v;
	e[cnt22].nxt=head[u];
	head[u]=cnt22;
}
void tarjan(int u,int fa){
	int son=0;
	low[u]=dfn[u]=++tot;
	for(int i=fir[u];i;i=nxt[i]){
		int v=to[i];
		if(!dfn[v]){
			tarjan(v,i);
			low[u]=min(low[u],low[v]);
			if(low[v]==dfn[v]){
				cut[i]=cut[i^1]=1;
				cut2[i]=cut2[i^1]=1;
			}
		}else if(i!=(fa^1)) low[u]=min(low[u],dfn[v]);
	}
}
void dfs(int x){
	s[x]=dcc; //x的边双。 
	if(x) ans[dcc].push_back(x);
	for(int i=fir[x];i;i=nxt[i]){
		int y=to[i];
		if(s[y]||cut[i]) continue;
		dfs(y);
	}
}
int ls[N*64],rs[N*64];
	int tree[N*64];
	int rt[N];
int cnt2;
	int t2[N*64],rt2[N],ls2[N*64],rs2[N*64];
	#define max(x,y) x<y?y:x
	inline void push_up(int p){
		tree[p]=max(tree[ls[p]],tree[rs[p]]);
		return ;
	}
	#define MID int mid=(l+r)>>1;
	int update(int p,int l,int r,int x,int k){
		if(!p) p=++cnt;
		if(l==r) {
			tree[p]+=k;
			return p;
		}
		MID;
		if(x<=mid) ls[p]=update(ls[p],l,mid,x,k);
		else rs[p]=update(rs[p],mid+1,r,x,k);
		push_up(p);
		return p;
	}
	int update2(int p,int l,int r,int x,int k){
		if(!p) p=++cnt2;
		if(l==r) {
			t2[p]+=k;
			return p;
		}
		MID;
		if(x<=mid) ls2[p]=update2(ls2[p],l,mid,x,k);
		else rs2[p]=update2(rs2[p],mid+1,r,x,k);
		t2[p]=max(t2[ls2[p]],t2[rs2[p]]);
		return p;
	}
	int merge(int p,int q,int l,int r){
		if(!p||!q) return p+q;
		if(l==r){
			tree[p]+=tree[q];
			return p;
		}
		MID;
		ls[p]=merge(ls[p],ls[q],l,mid);
		rs[p]=merge(rs[p],rs[q],mid+1,r);
		push_up(p);
		return p;
	}	
	int merge2(int p,int q,int l,int r,int k){
		if(!p||!q) return p+q;
		if(l==r){
			if(k==-1)tree[p]-=t2[q];
			else tree[p]+=t2[q];
			return p;
		}
		MID;
		ls[p]=merge2(ls[p],ls2[q],l,mid,k);
		rs[p]=merge2(rs[p],rs2[q],mid+1,r,k); 
		push_up(p); 
		return p;
	}	
	int merge3(int p,int q,int l,int r){
		if(!p||!q) return p+q;
		if(l==r){
			t2[p]+=t2[q];
			return p;
		}
		MID;
		ls2[p]=merge3(ls2[p],ls2[q],l,mid);
		rs2[p]=merge3(rs2[p],rs2[q],mid+1,r); 
		t2[p]=max(t2[ls2[p]],t2[rs2[p]]);
		return p;
	}
int Ans,anss[N]; 
int dfn2[N],a[N],dep[N];
void dfs2(int x,int fa){
	dep[x]=dep[fa]+1;
		dfn2[x]=1;
		for(int i=head[x];i;i=e[i].nxt){
			int v=e[i].to;
			if(v==fa) continue;
			dfs2(v,x);
			merge(rt[x],rt[v],1,n);
		}
		anss[x]=tree[rt[x]];
}
int dfn3[N],anss2[N],rot[N];
void dfs3(int root,int x,int fa){
	rot[x]=root;
	dfn3[x]=1;
		for(int i=head[x];i;i=e[i].nxt){
			int v=e[i].to;;
			if(v==fa) continue;
			dfs3(root,v,x);
			merge2(rt[root],rt2[v],1,n,-1);
			anss2[v]=tree[rt[root]];
			merge2(rt[root],rt2[v],1,n,1);
			merge3(rt2[x],rt2[v],1,n);
		}
}
inline void write(int p){
	printf("%d ",p);
} 
int b[N],c[N];
int main(){
	freopen("exam.in","r",stdin);
	freopen("exam.out","w",stdout);
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read(),b[i]=a[i],c[i]=a[i];
	sort(b+1,b+1+n);
	int toto=unique(b+1,b+1+n)-b-1;
	for(int i=1;i<=n;i++){
		a[i]=lower_bound(b+1,b+1+toto,c[i])-b;
	}
	
	for(int i=1;i<=m;i++){
		int u=read(),v=read();
		add(u,v);
		add(v,u);
	}
	for(int i=1;i<=n;i++) {
		if(!dfn[i]){
			tarjan(i,0);
		}
	}
	for(int i=1;i<=n;i++){
		if(!s[i]){
			++dcc;
			dfs(i);
		}
	}
	for(int i=2;i<=m*2+1;i+=2){
		int u=to[i],v=to[i^1];
		if(cut[i]==1) {
			ADD(s[u],s[v]);
			ADD(s[v],s[u]);
			cut[i^1]=0;
		}
	}
	for(int i=1;i<=dcc;i++){
		for(int j=1;j<=ans[i].size();j++) {
			int u=s[ans[i][j-1]];
			rt[u]=update(rt[u],1,n,a[ans[i][j-1]],1); 
			rt2[u]=update2(rt2[u],1,n,a[ans[i][j-1]],1);
		}
	}

	for(int i=1;i<=dcc;i++) {
		if(!dfn2[i]) {
			dfs2(i,0);
			Ans+=tree[rt[i]];
		}
	}
	int c=0;
	for(int i=1;i<=dcc;i++) {
		if(!dfn3[i]) {
			dfs3(i,i,0);
			c+=t2[rt2[i]];
		}
	}		

	for(int i=2;i<=m*2+1;i+=2){
		int u=to[i],v=to[i^1];
		if(cut2[i]==1) {
			int a=s[u],b=s[v];
			if(dep[a]<dep[b]) swap(a,b);	 ////
			write(Ans-anss[rot[b]]+anss2[a]+anss[a]);		
			cut2[i^1]=0;
		}else{
			write(Ans);		
		}
	}
	
	return 0;
}

