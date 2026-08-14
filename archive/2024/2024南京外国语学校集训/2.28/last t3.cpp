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
	freopen("rugby.in","r",stdin);
	freopen("rugby.out","w",stdout);
}
inline void cmin(int &a,int b) {
	return (a>b)&&(a=b),void();	
}
int mod;
const int N=2e5+5;
namespace seg{
	struct tree{
		int mn,mx,ls,rs;
		int tag;
	}t[N*100];	 
	#define ls(x) t[x].ls
	#define rs(x) t[x].rs
	#define mid (l+r>>1)
	void push_up(int p) {
		t[p].mx=max(t[ls(p)].mx,t[rs(p)].mx)+t[p].tag;
		t[p].mn=min(t[ls(p)].mn,t[rs(p)].mn)+t[p].tag;
	}
	int cnt;
	void update(int &p,int l,int r,int nl,int nr,int k=1) {
		if(nl>nr) return ;
		if(!p) p=++cnt;
		if(nl<=l&&r<=nr) {
			t[p].tag+=k;
			t[p].mx+=k,t[p].mn+=k;
			return ;
		}
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);return ;
	}
	int merge(int p,int q,int l,int r) {
		if(!p||!q) return p+q;
		if(l==r) {
			t[p].mn+=t[q].mn,t[p].mx+=t[q].mx;
			return p;
		}
		t[p].tag+=t[q].tag;
		ls(p)=merge(ls(p),ls(q),l,mid);
		rs(p)=merge(rs(p),rs(q),mid+1,r);
		push_up(p);
		return p;
	}
	void checkmin(int &p,int l,int r,int k,int add) {
		if(!p) p=++cnt;
		if(t[p].mx+add<=k) return ; 
		if(t[p].mx==t[p].mn) { 
			t[p].tag+=k-t[p].mn-add; 
			t[p].mx+=k-t[p].mn-add,t[p].mn+=k-t[p].mn-add; 
			return ;
		}
		checkmin(ls(p),l,mid,k,add+t[p].tag);
		checkmin(rs(p),mid+1,r,k,add+t[p].tag);
		push_up(p);
	}
	int query(int p,int l,int r,int x,int add) {
		if(l==r) {
			return t[p].mx+add;
		}
		if(x<=mid) return query(ls(p),l,mid,x,add+t[p].tag);
		else return query(rs(p),mid+1,r,x,add+t[p].tag);
	}
}
//
using namespace seg;
struct node{
	int x,y,l,r;
}a[N];
int rt[N];
void dfs(int x) {
	int i=x;
	if(a[i].x<a[i].y) {
		update(rt[x],0,mod-1,0,mod-1-a[i].y,1);
		update(rt[x],0,mod-1,mod-a[i].x,mod-1,1);
	}else if(a[i].x>a[i].y) {
		update(rt[x],0,mod-1,mod-a[i].x,mod-a[i].y-1,1);
	}
	if(a[i].l) {
		dfs(a[i].l),rt[x]=merge(rt[x],rt[a[i].l],0,mod-1);
	}
	if(a[i].r)  dfs(a[i].r),rt[x]=merge(rt[x],rt[a[i].r],0,mod-1);
	int mn=t[rt[x]].mn;
	checkmin(rt[x],0,mod-1,mn+1,0);
	return ;
}
void work() {
	int n=read();
	mod=read();
	for(int i=1;i<=n;i++) {
		a[i].x=read(),a[i].y=read();
		a[i].l=read(),a[i].r=read();
	}
	dfs(1);
	printf("%d\n",query(rt[1],0,mod-1,0,0));
}
int main(){
	fil();
	work();
	return 0;
}

