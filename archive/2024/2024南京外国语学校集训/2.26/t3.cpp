#include <bits/stdc++.h>
#define int long long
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
	freopen("snow.in","r",stdin);
	freopen("snow.out","w",stdout);
}
const int N=1e6+55;
int a[N];
namespace seg{
	struct tree{
		int sum,cnt,val,tag;
	}t[N*4];
	void push_down(int p,int l,int r) {
		if(!t[p].tag) return ;
		t[ls(p)].tag+=t[p].tag,t[rs(p)].tag+=t[p].tag;
		t[ls(p)].sum+=t[p].tag*(t[ls(p)].cnt),t[rs(p)].sum+=t[p].tag*(t[rs(p)].cnt);
		t[p].tag=0;
	}
	pii qry(int p,int l,int r,int lim) {
		if(t[p].val<=lim) {
			return {0,0};
		}
		if(l==r) {
			return {t[p].sum,t[p].cnt};
		}
		
		push_down(p,l,r);
		if(t[rs(p)].val>lim) {
			pii res=qry(rs(p),mid+1,r,lim);
			return {res.fi+t[p].sum-t[rs(p)].sum,res.se+t[p].cnt-t[rs(p)].cnt};
		}
		return qry(ls(p),l,mid,lim);
	}
	void push_up(int p,int l,int r) {
		t[p].sum=t[rs(p)].sum;
		t[p].cnt=t[rs(p)].cnt;
		t[p].val=max(t[ls(p)].val,t[rs(p)].val);
		pii res=qry(ls(p),l,mid,t[rs(p)].val);
		t[p].sum+=res.fi;
		t[p].cnt+=res.se;		
	}
	void build(int p,int l,int r) {
		if(l==r) {
			t[p].cnt=1;
			t[p].val=a[l];
			return ;
		}
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
		push_up(p,l,r);
	}
	void update(int p,int l,int r,int nl,int nr,int k) {
		if(nl<=l&&r<=nr) {
			t[p].sum+=k*(t[p].cnt),t[p].tag+=k;
			return ;
		}
		push_down(p,l,r);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p,l,r);
		return ;
	}
	pii query(int p,int l,int r,int nl,int nr,int lim) {
		if(nl<=l&&r<=nr) {
			return {qry(p,l,r,lim).fi,max(t[p].val,lim)};/*?*/
		}	
		push_down(p,l,r);
		pii ans={0,lim};
		if(mid<nr)	{
			ans=query(rs(p),mid+1,r,nl,nr,lim);
		}
		if(nl<=mid) {
			pii res=query(ls(p),l,mid,nl,nr,ans.se);
			ans={ans.fi+res.fi,res.se};
		}
		return ans;
	}
}
//using namespace seg;
signed main(){
	fil();
	int n=read();
	int q=read();
	for(int i=1;i<=n;i++) a[i]=read();
	build(1,1,n);
	for(int i=1;i<=q;i++) {
		int op=read(),l=read(),r=read();
		if(op==1) {
			int k=read();
			update(1,1,n,l,r,k);
		} else{
			pii c=query(1,1,n,l,r,0);
			printf("%lld\n",c.se==a[l]?c.fi:-1);	
		}
	}
	//fil();
	return 0;
}

