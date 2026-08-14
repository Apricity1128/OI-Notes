#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
const int SIZE=1<<14;
char getc(){
    static char buf[SIZE],*begin=buf,*end=buf;
    if(begin==end){
        begin=buf;
        end=buf+fread(buf,1,SIZE,stdin);   //精髓读入
    }
    return *begin++;   //返回读入 
}
using namespace std;
//#define getchar getc
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("edge5.in","r",stdin);
	freopen("edge.out","w",stdout);
}
const int N=1e5+500;
int siz[N],dep[N],f[N],top[N],id[N],cnt,son[N];
vector<int>s[N]; 
struct edge{
	int to,nxt;
}e[N*2];
int tot=1; 
int head[N];
inline void add(int u,int v) {
	e[++tot].nxt=head[u],e[tot].to=v;head[u]=tot;
	return ;
}
void dfs1(int x,int fa) {
	siz[x]=1;dep[x]=dep[fa]+1;f[x]=fa;
	int maxson=-1;
	for(int i=head[x];i;i=e[i].nxt) {
		int y=e[i].to;
		if(y==fa) continue;
		dfs1(y,x);
		siz[x]+=siz[y];
		if(siz[y]>maxson) {
			maxson=siz[y];son[x]=y;
		}
	}
}
void dfs2(int x,int topf) {
	top[x]=topf;
	id[x]=++cnt;	
	if(!son[x]) return ;
	dfs2(son[x],topf);
for(int i=head[x];i;i=e[i].nxt) {
		int y=e[i].to;		if(y==f[x]||y==son[x]) continue;
		dfs2(y,y);
	}
}
int t[N*4],tag[N*4],tl[N*4],tr[N*4];
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define mid ((l+r)>>1)
inline void push_up(int p) {
	t[p]=t[ls(p)]+t[rs(p)]-(tr[ls(p)]==tl[rs(p)]);
	tl[p]=tl[ls(p)],tr[p]=tr[rs(p)];
}
inline void push_down(int p,int l,int r) {
	if(tag[p]==-1) return ;
	tag[ls(p)]=tag[p],tag[rs(p)]=tag[p];
	t[ls(p)]=1,t[rs(p)]=1;
	tl[ls(p)]=tr[ls(p)]=tag[p],tl[rs(p)]=tr[rs(p)]=tag[p];
	tag[p]=-1;
	return ;
}
void update(int p,int l,int r,int nl,int nr,int k) {
//	if(nl>nr) return ;
	if(nl<=l&&r<=nr) {
		t[p]=1;tag[p]=k;
		tl[p]=k,tr[p]=k;
		return ;
	}
	push_down(p,l,r);	
	if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
	if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
	push_up(p);
	return ;
}
#define pi pair<int,pair<int,int> > 
inline pi merge(pi a,pi b) {
	pi t=b,ans=a;
	ans.fi+=t.fi;
	if(ans.se.se==t.se.fi) {
		ans.fi--;
	}
	ans.se.se=t.se.se;
	if(ans.se.fi==0) ans.se.fi=t.se.fi;
	return ans;
}
pi query(int p,int l,int r,int nl,int nr) {
//	if(nl>nr) return 0;
	if(nl<=l&&r<=nr) {
		return pi(t[p],pii(tl[p],tr[p]));
	}
	push_down(p,l,r);
	pi ans=pi(0,pii(0,0));
	if(nl<=mid) ans=query(ls(p),l,mid,nl,nr);
	if(mid<nr) {
		pi t=query(rs(p),mid+1,r,nl,nr);
		ans=merge(ans,t);
	} 
	return ans;
}
int n;
inline void upd(int x,int y,int tim) {
	while(top[x]!=top[y]) {
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		update(1,1,n,id[top[x]],id[x],tim);
		x=f[top[x]];
	}
	if(dep[x]>dep[y]) swap(x,y);
	update(1,1,n,id[x],id[y],tim);
	return ;
}
inline void write(int x) {
    if(x<0)
        putchar('-'),x=-x;
    if(x>9)
        write(x/10);
    putchar(x%10+'0');
    return;
}
inline int qry(int x,int y) {
	int ans=0;
	while(top[x]!=top[y]) {
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		ans+=query(1,1,n,id[top[x]],id[x]).fi;
		ans-=(query(1,1,n,id[top[x]],id[top[x]]).se.fi==query(1,1,n,id[f[top[x]]],id[f[top[x]]]).se.fi);
		x=f[top[x]]; 
	}
	if(dep[x]>dep[y]) swap(x,y);
	ans+=query(1,1,n,id[x],id[y]).fi;
	return ans;
}
int m,w[N];
void work() {
	n=read(),m=read();
	cnt=0;
	memset(son,0,sizeof son);
	tot=1;
	memset(head,0,sizeof head);
	for(int i=1;i<=n;i++) w[i]=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read();add(u,v);add(v,u);
	}
	dfs1(1,0);dfs2(1,1);
	memset(tag,-1,sizeof tag);
	memset(t,0,sizeof t);
	for(int i=1;i<=n;i++) {
		update(1,1,n,id[i],id[i],w[i]);
	}
	for(int i=1;i<=m;i++) {
		char op;
		cin>>op;
		int u=read(),v=read();
		if(op=='C') {
			upd(u,v,read());
		}else{
			write(qry(u,v));putchar('\n');
		}
	}
	return ;
}
int main(){
//	fil();
	int T=1;
	while(T--) work();
	return 0;
}
