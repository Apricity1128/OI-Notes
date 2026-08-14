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
	freopen("journey5.in","r",stdin);
//	freopen("data.out","w",stdout);
}
vector<int>t_pos,vvv;
const int N=2e5+500,inf=1.5e9+7;
struct tree{
	int t[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1)
	inline void push_up(int p) {
		t[p]=max(t[ls(p)],t[rs(p)]);
	}
	tree() {
		memset(t,-0x3f,sizeof t);
	}
	void update(int p,int l,int r,int x,int k) {
		vvv.push_back(p);
		t_pos.push_back(p);
		if(l==r) {
			t[p]=max(t[p],k);
			return ;
		}
		if(x<=mid) update(ls(p),l,mid,x,k);
		else update(rs(p),mid+1,r,x,k);
		push_up(p);
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nr==-1) return -inf; 
		if(nl>nr) return -inf;
		if(nl<=l&&r<=nr) return t[p];
		int ans=-inf;
		if(nl<=mid) ans=max(ans,query(ls(p),l,mid,nl,nr));
		if(mid<nr) ans=max(ans,query(rs(p),mid+1,r,nl,nr));
		return ans;
	}
}t1,t2;
/* t1:dif-col t2:same-col */
int vis[N];
struct node{
	int v,w;
};
bool cmp(node a,node b) {
	return a.w<b.w;
}
vector<node> s[N];
int siz[N],ms[N],rt;
void calcsiz(int x,int fa,int tot) {
	siz[x]=1,ms[x]=0;
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(y==fa||vis[y]) continue;
		calcsiz(y,x,tot);
		ms[x]=max(ms[x],siz[y]);
		siz[x]+=siz[y];
	}
	ms[x]=max(ms[x],tot-siz[x]);
	if(ms[x]<ms[rt]) rt=x;
} 
int ans;
int v[N],n,L,R;
vector<node>vec;
void calcdis(int x,int fa,int prew,int dis,int len,int rtw) {
	if(t2.query(1,0,n,max(0,L-len),max(-1,R-len))-v[rtw]+dis>ans) {
		ans=t2.query(1,0,n,max(0,L-len),max(-1,R-len))-v[rtw]+dis;
	} 
	ans=max(ans,t1.query(1,0,n,max(0,L-len),max(-1,R-len))+dis);
	vec.push_back(node{len,dis});
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa||vis[y]) continue;
		calcdis(y,x,w,dis+(w!=prew)*v[w],len+1,rtw);
	}
}
void dfz(int x,int fa,int tot) {
	vis[x]=1;
	int lasw=0;
	vector<node>lascol;
//	cout<<x<<endl;
	for(int i=0;i<s[x].size();i++) { 
		int y=s[x][i].v,w=s[x][i].w;
		if(y==fa||vis[y]) continue;	
		if(w!=lasw) {
//			cout<<y<<" "<<w<<endl;
			//should we clear?
			for(int pp:vvv) {
				t2.t[pp]=-inf;
			}
			vvv.clear();
			for(node t:lascol) {
				t1.update(1,0,n,t.v,t.w);
			}
			lascol.clear();
		}
		lasw=w;
		calcdis(y,x,w,v[w],1,w);
		ans=max(ans,t1.query(1,0,n,L,R));
		for(node t:vec) {
			lascol.push_back(t);
			t2.update(1,0,n,t.v,t.w);
		}
		vec.clear();
	}
	for(int p:t_pos) {
		t1.t[p]=t2.t[p]=-inf;
	}
	t_pos.clear(); 
	for(int i=0;i<s[x].size();i++) {
		int y=s[x][i].v;
		if(y==fa||vis[y]) continue;
		int stot=(siz[y]>=siz[x]?tot-siz[x]:siz[x]);
		rt=0;
		calcsiz(y,x,stot),dfz(rt,x,stot);
	}
}
int m;
int main(){
//	fil(); 	
	n=read(),m=read(),L=read(),R=read();
	for(int i=1;i<=m;i++) v[i]=read();
	for(int i=1;i<n;i++) {
		int u=read(),v=read(),w=read();
		s[u].push_back(node{v,w});s[v].push_back(node{u,w});
	}
	for(int i=1;i<=n;i++) sort(s[i].begin(),s[i].end(),cmp);
	ms[0]=inf;ans=-inf;rt=0;
	calcsiz(1,0,n);
	dfz(rt,0,n);
	cout<<ans<<endl; 
	return 0;
}

