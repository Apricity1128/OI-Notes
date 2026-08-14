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
const int N=5e5,M=2e6+50;
struct edge{
	int to,w,nxt;
}e[M];
int tot=1;
int head[N],now[N],dep[N];
void add(int u,int v,int w) {
	e[++tot].to=v,e[tot].nxt=head[u],e[tot].w=w;
	head[u]=tot;
}
void ad(int u,int v,int w) {
	add(u,v,w);add(v,u,0);
}
int st,ed,n,m;
const int inf=1e9+7;
bool bfs() {
	for(int i=1;i<=N-10;i++) dep[i]=inf;
	dep[st]=0;now[st]=head[st];
	queue<int>q;
	q.push(st);
	while(!q.empty()) {
		int x=q.front();q.pop();
		for(int i=head[x];i;i=e[i].nxt) {
			int y=e[i].to,w=e[i].w;
			if(dep[y]>inf-10&&w) {
				dep[y]=dep[x]+1;now[y]=head[y];
				q.push(y);
			}
		}
	}
	return dep[ed]<inf-100;
}
int dfs(int x,int sum) {
	if(x==ed) return sum;
	int res=0;
	for(int i=now[x];i&&sum;i=e[i].nxt) {
		now[x]=i;
		int y=e[i].to,w=e[i].w;
		if(dep[y]==dep[x]+1&&w) {
			int flow=dfs(y,min(sum,w));
			sum-=flow,res+=flow;
			e[i].w-=flow,e[i^1].w+=flow;
		}
	}
	return res;
}
int dinic() {
	int ans=0;
	while(bfs()) {
		ans+=dfs(st,inf);
	}
	return ans;
}
vector<int>vec;
int cnt;
struct seg{
	#define mid (l+r>>1)
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1) 
	int t[N*4][2];//0:up,1:down
	void build(int p,int l,int r) {
		if(l==r) {
			t[p][0]=t[p][1]=l; //
			return ;
		}
		t[p][0]=++cnt,t[p][1]=++cnt;
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
		ad(t[ls(p)][0],t[p][0],inf);
		ad(t[rs(p)][0],t[p][0],inf);
		ad(t[p][1],t[ls(p)][1],inf);
		ad(t[p][1],t[rs(p)][1],inf);
	}
	void upd(int p,int l,int r,int nl,int nr,int typ) {
		if(nl<=l&&r<=nr) {
			vec.push_back(t[p][typ]);
			return ;
		}
		if(nl<=mid) upd(ls(p),l,mid,nl,nr,typ);
		if(mid<nr) upd(rs(p),mid+1,r,nl,nr,typ);
	}
}tt;
int k;
void add_ed(int l,int r,int u,int v,int t) {
	tt.upd(1,1,k,l,r,0);
	cnt++;
	for(int x:vec) ad(x,cnt,inf);
	vec.clear();
	tt.upd(1,1,k,u,v,1);
	cnt++;
	for(int x:vec) ad(cnt,x,inf);
	ad(cnt-1,cnt,t);
	vec.clear();
}
int main(){
	//fil();
	n=read(),m=read(),k=read();
	st=0,ed=k;cnt=k;
	tt.build(1,1,k);
	for(int i=1;i<=m;i++) {
		int op=read(),t=read();
		if(op==1) {
			int a=read(),b=read();
			ad(a,b,t);
		}else if(op==2) {
			int l=read(),r=read(),b=read();
			add_ed(l,r,b,b,t);
		}else if(op==3) {
			int l=read(),r=read(),b=read();
			add_ed(l,l,r,b,t);

		}else if(op==4) {
			int l=read(),r=read(),u=read(),v=read();
			add_ed(l,r,u,v,t);
		}
	}
	ad(st,1,n);
	cout<<dinic()<<endl;
	return 0;
}


