#include <bits/stdc++.h>
#define int long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
const int none=1145141919810;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("cpu.in","r",stdin);
	freopen("cpu.out","w",stdout);
}
const int N=1e5+500;
int a[N];
namespace seg{
	struct tree{
		int vis,t1,t2,mt1,mt2,val,mval;
	}t[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1)
	#define inf 0x3f3f3f3f3f
	void push_up(int p) {
		t[p].val=max(t[ls(p)].val,t[rs(p)].val);
		t[p].mval=max(t[ls(p)].mval,t[rs(p)].mval);
	}
	void adddown(int p,int add,int madd) {
		/*information*/
		t[p].mval=max(t[p].mval,t[p].val+madd); 
		t[p].val+=add;
		/*tag*/
		if(t[p].vis) {
			t[p].mt2=max(t[p].mt2,t[p].t2+madd);
			t[p].t2+=add;
		}else{
			t[p].mt1=max(t[p].mt1,t[p].t1+madd);
			t[p].t1+=add;
		}
	}
	void upddown(int p,int upd,int mupd) {
		/*information*/
		t[p].mval=max(t[p].mval,mupd);
		t[p].val=upd;
		/*tag*/
		if(t[p].vis) {
			t[p].mt2=max(t[p].mt2,mupd);
			t[p].t2=upd;
		}else{
			t[p].vis=1;
			t[p].mt2=mupd;
			t[p].t2=upd;
		}
	}
	void down(int p,tree tag) {
		adddown(p,tag.t1,tag.mt1);
		if(!tag.vis) return ;
		upddown(p,tag.t2,tag.mt2);
		t[p].vis=1;				
	}
	void push_down(int p) {
		down(ls(p),t[p]);
		down(rs(p),t[p]);
		t[p].vis=0;
		t[p].t1=t[p].mt1=0;
	}
	void update(int p,int l,int r,int nl,int nr,int k,int typ) {
		if(nl<=l&&r<=nr) {
			if(typ==0)down(p, tree{0,k,0,k} );
			else down(p,tree{1,0,k,0,k});
			return ;
		}
		push_down(p);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k,typ);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k,typ);
		push_up(p);
	}
	int query(int p,int l,int r,int nl,int nr,int typ) {
		if(nl<=l&&r<=nr) {
			if(typ==0) return t[p].val;
			else return t[p].mval;
		}
		push_down(p);
		int ans=-inf;
		if(nl<=mid) ans=max(ans,query(ls(p),l,mid,nl,nr,typ));
		if(mid<nr) ans=max(ans,query(rs(p),mid+1,r,nl,nr,typ));
		return ans;
	}
	void build(int p,int l,int r) {
		if(l==r) {
			t[p]=tree{0,0,0,0,0,a[l],a[l]};
			return ;
		}
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
		push_up(p); 
	}
}
signed main(){
	//fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
	}
	int m=read();
	seg::build(1,1,n);
	for(int i=1;i<=m;i++) {
		char c;
		cin>>c;
		int x=read(),y=read();
		if(c=='Q') {
			printf("%lld\n",seg::query(1,1,n,x,y,0));
		}else if(c=='A') {
			printf("%lld\n",seg::query(1,1,n,x,y,1));
		}else if(c=='P') {
			int z=read();
			seg::update(1,1,n,x,y,z,0);
		}else{
			int z=read();
			seg::update(1,1,n,x,y,z,1);			
		}
	}
	return 0;
}

