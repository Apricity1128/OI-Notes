#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int h=0,tag=1;char c=getchar();
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("history.in","r",stdin);
//	freopen("history.out","w",stdout);
}
const int N=1e5+500;
const int inf=0;
struct SEG{
	struct tree{
		int cnt,val,tag;
		tree() {
			cnt=0;
			val=inf;
			tag=0;
			return ;
		}
	}t[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid ((l+r)>>1) 
	void build(int p,int l,int r) {
		t[p].val=inf;
		t[p].cnt=t[p].tag=0;
		if(l==r) return ;
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
	}
	tree merge(tree l,tree r) {
		tree c;
		c.val=min(l.val,r.val);
		c.cnt=0;
		if(c.val==l.val) {
			c.cnt+=l.cnt;
		}
		if(c.val==r.val) {
			c.cnt+=r.cnt;
		}
		return c;
	} 
	void push_up(int p) {
		t[p]=merge(t[ls(p)],t[rs(p)]);
		return ;
	}
	void down(int p,int k){	
		t[p].val+=k;
		t[p].tag+=k;
		return ;
	}
	void push_down(int p){
		if(t[p].tag==0) return ;
		t[ls(p)].val+=t[p].tag,t[ls(p)].tag+=t[p].tag,t[rs(p)].val+=t[p].tag,t[rs(p)].tag+=t[p].tag;
//		down(ls(p),t[p].tag);down(rs(p),t[p].tag);
		t[p].tag=0;
		return ; 
	}
	void update(int p,int l,int r,int nl,int nr,int k){
		if(l>r) return ;
		if(nl<=l&&r<=nr) {
			t[p].val+=k,t[p].tag+=k;
//			down(p,k);
			return ;
		}
		push_down(p);
		if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
	}
	int qmin(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) return t[p].val;
		push_down(p);
		int ans=1e9;
		if(nl<=mid) ans=min(ans,qmin(ls(p),l,mid,nl,nr));
		if(mid<nr) ans=min(ans,qmin(rs(p),mid+1,r,nl,nr));
		return ans;
	}
	tree query(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) {
			return t[p];
		}
		push_down(p);
		tree ans1;
		ans1.val=1e9;
		if(nl<=mid) ans1=query(ls(p),l,mid,nl,nr);
		if(mid<nr) ans1=merge(ans1,query(rs(p),mid+1,r,nl,nr));
		return ans1;
	}
}t;
struct QP{
	int l,r,ans,id;
}ask[N];
bool cmp(QP a,QP b){
	if(a.r==b.r) return a.l<b.l;
	return a.r<b.r;
}
int pos[N],a[N],q_ans[N];
int n,q,op;
void work1() {
	t.build(1,1,n);
	for(int i=1;i<=n;i++) pos[a[i]]=i;
	for(int i=1;i<=q;i++) {
		int l=read(),r=read();
		ask[i]=QP{l,r,0,i};
	}
	sort(ask+1,ask+1+q,cmp);
	t.update(1,1,n,1,1,1);
	t.update(1,1,n,1,2,1);
	cout<<t.qmin(1,1,n,1,1)<<endl;
}
signed main(){
	fil();
	n=read(),op=read(),q=read();
	for(int i=1;i<=n;i++) a[i]=read();
	if(op==0) work1();
 
	return 0;
}

