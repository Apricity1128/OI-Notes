#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
	freopen("disiti.in","r",stdin);
	freopen("disiti.out","w",stdout);
}
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=3e5+505;
struct seg{
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1)
	int t[N*4];
	void push_up(int p) {
		t[p]=t[ls(p)]+t[rs(p)];
	}
	void update(int p,int l,int r,int x,int k) {
		if(l==r) {
			t[p]=k;
			return ;
		}
		if(x<=mid) update(ls(p),l,mid,x,k);
		else update(rs(p),mid+1,r,x,k);
		push_up(p);
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nl>nr) return 0;
		if(nl<=l&&r<=nr) {
			return t[p];
		}
		int ans=0;
		if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
		if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
		return ans;
	}
}t,t2;
struct ask{
	int op,u,v;
}q[N];
set<int>st[N];
int n,m;
int a[N],mi[N],ma[N];
int minn(int x) {
	if(st[x].size()<=0) return -1;
	return *st[x].begin();
}
int maxx(int x) {
	if(st[x].size()<=0) return -1;
	auto y=st[x].end();y--;
	return *y;
}
int f[N];

int main() {
	fil();
	n=read(),m=read();
	memset(mi,0x3f,sizeof mi);
	for(int i=1;i<=n;i++) {
		a[i]=read();
		st[a[i]].insert(i);
		mi[a[i]]=min(mi[a[i]],i);
		ma[a[i]]=max(ma[a[i]],i);
	}
	for(int i=1;i<n;i++) {
		int u=read(),v=read();
//		s[u].push_back(v);s[v].push_back(u);
	}
		
	int tot=0;
	for(int i=1;i<=n;i++) {
		if(!st[i].empty()) tot++,t.update(1,1,n,ma[i],1),t2.update(1,1,n,mi[i],1);
	}
	for(int i=1;i<=m;i++) {
		int op=read(),u=read(),v=read();
		q[i]=ask{op,u,v};
		if(op==1) {
			int lascol=a[u];
			if(st[a[u]].size()==1) {
				st[a[u]].erase(u);
				t.update(1,1,n,u,0),t2.update(1,1,n,u,0);
			} 
			if(u==minn(a[u])) {
				t2.update(1,1,n,u,0);
				if(st[a[u]].find(u)!=st[a[u]].end())st[a[u]].erase(u);
				if(minn(a[u])!=-1) t2.update(1,1,n,minn(a[u]),1);
			}
			if(u==maxx(a[u])) {
				t.update(1,1,n,u,0);
				if(st[a[u]].find(u)!=st[a[u]].end()) st[a[u]].erase(u);
				if(maxx(a[u])!=-1) t.update(1,1,n,maxx(a[u]),1);
			}
			if(st[a[u]].find(u)!=st[a[u]].end()) st[a[u]].erase(u);
			if(st[a[u]].size()==0) tot--;
			int _minn=minn(v),_maxx=maxx(v);
			st[v].insert(u);
			a[u]=v;
			if(st[v].size()==1) tot++;
			if(u==minn(v)) {
				if(_minn!=-1) t2.update(1,1,n,_minn,0);
				t2.update(1,1,n,u,1);
			}
			if(u==maxx(v)) {
				if(_maxx!=-1) t.update(1,1,n,_maxx,0);
				t.update(1,1,n,u,1);
			}
		}
		if(op==2) {
			if(u>v) swap(u,v);
			printf("%d\n",tot-t.query(1,1,n,1,u-1)-t2.query(1,1,n,v+1,n));
		}
	}
	
	return 0;
}

