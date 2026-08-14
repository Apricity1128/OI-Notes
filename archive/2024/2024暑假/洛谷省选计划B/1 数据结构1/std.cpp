#include<cstdio>
#include<queue>
int cnt=0,num=0,tot=0;
int DEPTH_MAX;
int a[100005];
int rt[100005],lson[10000005],rson[10000005],mn[10000005];
int dfn[100005],dep[100005],high[100005];
int h[100005],to[200005],ver[200005];
inline int read() {
	register int x=0,f=1;register char s=getchar();
	while(s>'9'||s<'0') {if(s=='-') f=-1;s=getchar();}
	while(s>='0'&&s<='9') {x=x*10+s-'0';s=getchar();}
	return x*f;
}
inline int max(const int &x,const int &y) {return x>y? x:y;}
inline int min(const int &x,const int &y) {return x<y? x:y;}
inline void add(int x,int y) {to[++cnt]=y;ver[cnt]=h[x];h[x]=cnt;}
inline void dfs(int x,int fa) {
	dfn[x]=++num; DEPTH_MAX=max(DEPTH_MAX,dep[x]);
	for(register int i=h[x];i;i=ver[i]) {
		int y=to[i]; if(y==fa) continue;
		dep[y]=dep[x]+1; dfs(y,x);
	}
	high[x]=num;
}
inline void assign(int x,int y) {mn[x]=mn[y]; lson[x]=lson[y]; rson[x]=rson[y];}
inline void changeTree(int &p,int lst,int l,int r,int x,int val) {
	if(!p||p==lst) assign(p=++tot,lst); 
	if(mn[p]) mn[p]=min(mn[p],val);
	else mn[p]=val;
	if(l==r) return;
	int mid=l+r>>1;
	if(x<=mid) changeTree(lson[p],lson[lst],l,mid,x,val);
	else changeTree(rson[p],rson[lst],mid+1,r,x,val);
}
//inline void change(int &p,int l,int r,int x,int val) {
//	if(!p) {p=++tot; mn[p]=val;} else {mn[p]=min(mn[p],val);}//exists mn[p]=0
//	if(l==r) return;
//	int mid=l+r>>1;
//	if(x<=mid) change(lson[p],l,mid,x,val);
//	else change(rson[p],mid+1,r,x,val);
//}
inline int ask(int p,int l,int r,int L,int R) {
	if(!p) return 1e9+5;
	if(L<=l&&r<=R) return mn[p];
	int mid=l+r>>1;
	if(R<=mid) return ask(lson[p],l,mid,L,R);
	if(L>mid) return ask(rson[p],mid+1,r,L,R);
	return min(ask(lson[p],l,mid,L,mid),ask(rson[p],mid+1,r,mid+1,R));
}
inline void bfs(int u) {
	std::queue<int> Q;
	Q.push(u); int cur=1;
	while(Q.size()) {
		int x=Q.front(); Q.pop();
		changeTree(rt[dep[x]],rt[dep[x]-1],1,num,dfn[x],a[x]);
		for(register int i=h[x];i;i=ver[i]) {
			int y=to[i]; if(dep[y]<dep[x]) continue;
			Q.push(y);
		}
	}
}
int main() {
	freopen("data.in","r",stdin);
	freopen("std.out","w",stdout);
	int n=read(),RT=read();
	for(register int i=1;i<=n;++i) a[i]=read();
	for(register int i=1;i<n;++i) {
		int x=read(),y=read();
		add(x,y); add(y,x);
	}
	dep[RT]=1; dfs(RT,-1); bfs(RT);
	int Q=read(),lastans=0;
	while(Q--) {
		int x=(read()+lastans)%n+1,k=(read()+lastans)%n;
		printf("%d\n",lastans=ask(rt[min(DEPTH_MAX,dep[x]+k)],1,num,dfn[x],high[x]));
	}
	return 0;
}


