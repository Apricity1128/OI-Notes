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
const int N=4e5+500,b=4e5+100,mod=1e9+7;
struct edge{
	int to,w,nxt,tag;
}e[N],e2[N];
int head[N],head2[N];
int tot;
void add(int u,int v){
	e[++tot].to=v;e[tot].nxt=head[u],e[tot].w=0,head[u]=tot;
	swap(u,v);
	e2[tot].to=v;e2[tot].nxt=head2[u],head2[u]=tot;
}
ll m2[N];
ll allone[N];
struct tree{
	int ls,rs;
	int hs2; 
}t[N*60];
#define ls(x) (t[x].ls)
#define rs(x) (t[x].rs)
#define mid ((l+r)>>1)
#define len (r-l+1) 
void push_up(int p,int l,int r) {
	t[p].hs2=((ll)t[ls(p)].hs2*m2[r-mid]%mod+(ll)t[rs(p)].hs2)%mod;
}	int cnt;

bool cmp(int p,int q,int l,int r) { //p<q:1 ,else 0
	if(l==r) {
		return t[p].hs2<=t[q].hs2;
	}
	if(t[ls(p)].hs2==t[ls(q)].hs2) {
		return cmp(rs(p),rs(q),mid+1,r);
	}else{
		return cmp(ls(p),ls(q),l,mid);
	}
}
int query(int p,int l,int r,int nl,int nr) {
	if(nl<=l&&r<=nr) {
		return t[p].hs2!=allone[r-l+1];
	}
	int ans=0;
	if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
	if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
	return ans;
}
void update0(int &p,int pre,int l,int r,int x) {
	p=++cnt;
	t[p]=t[pre];
	if(l==r) {
		t[p].hs2=1;
		return ;
	}
	if(x<=mid) update0(ls(p),ls(pre),l,mid,x);
	else update0(rs(p),rs(pre),mid+1,r,x);
	push_up(p,l,r);
} 
void build(int &p,int l,int r) {
	p=++cnt;
	if(l==r) {
		return ;
	}
	build(ls(p),l,mid);
	build(rs(p),mid+1,r);
	push_up(p,l,r); 
	return ;
}

int rt[N*2];
struct node{
	int v;
	int w; 
	bool operator < (node a) const{
		return !cmp(rt[w],rt[a.w],1,b);
	} 
};
bool cg[N],tag[N];
int las[N],tt[N];
std::priority_queue<node>q;
std::vector<node>s[N];
int vis[N],d[N]; 
void dij(int st){
	int tot=0;
	q.push(node{st,1});
	cg[st]=1;
	build(rt[++tot],1,b);
	d[st]=tot;
	while(!q.empty()) {
		int x=q.top().v;q.pop();
		if(vis[x]) continue;
		vis[x]=1;
		for(int i=head[x];i;i=e[i].nxt) {
			int y=e[i].to,k=e[i].w;
			/*add1*/
			int l=1,r=b-k,Mid,res=b-k;
			while(l<=r) {
				Mid=l+r>>1;
				if(query(rt[d[x]],1,b,Mid,b-k)) {
					res=Mid;
					l=Mid+1;
				}else{
					r=Mid-1;
				}
			}
			/*change0*/
			int p3=res;
			tot++;
			update0(rt[tot],rt[d[x]],1,b,p3);
			if(!cg[y]||!cmp(rt[d[y]],rt[tot],1,b)) {
				cg[y]=1;
				d[y]=tot;
				las[y]=x;
				q.push(node{y,d[y]});
			}
		}
	}
}
void check(int n) {
	int ed=n;
	while(ed!=1) {
		for(int i=head2[ed];i;i=e2[i].nxt) {
			if(e2[i].to==las[ed]) {
				tag[i]=1;
				ed=las[ed]; break;
			}
		}
	}
}
int a[N]; 
signed main(){
	int n=read(),m=read(),q=read();
	m2[0]=1;
	for(int i=1;i<=b-12;i++) m2[i]=m2[i-1]*2ll%mod;
	for(int i=1;i<=b-12;i++) allone[i]=(allone[i-1]*2ll%mod+1)%mod;
	for(int i=1;i<=m;i++) {
		int u=read(),v=read();
		add(u,v);		
	} 
	int tim=0;
	for(int i=1;i<=q;i++) {
		int x=read();a[i]=x;
		if(!tt[x]) tt[x]=i,e[x].w=2*q-(tim+1),tim++;
	}
	for(int i=1;i<=m;i++) if(!tt[i]) e[i].w=2*q-(tim+1),tim++;
//	for(int i=1;i<=n;i++) {
//		for(int j=head[i];j;j=e[j].nxt) {
//			cout<<i<<" "<<e[j].to<<" "<<e[j].w<<endl;
//		}
//	}
	memset(tt,0,sizeof t);
	dij(1);
	check(n);
	for(int i=1;i<=q;i++) {
		if(!tt[a[i]]&&!tag[a[i]]) puts("1"),tt[a[i]]=i;
		else puts("0");
	}
	//fil();
	return 0;
}
