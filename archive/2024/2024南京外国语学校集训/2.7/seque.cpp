#include <bits/stdc++.h>
#define int unsigned long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
//	freopen("match2.in","r",stdin);
//	freopen("array.out","w",stdout);
}
int n,q;
const int N=2.6e5+500;
namespace seg{
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1)
	struct tree{
		
		int t1,mt1,s1,ms1,cnt1;
		int t2,mt2,s2,ms2,cnt2;
		int t3,mt3,s3,ms3,cnt3; 
	}t[N*4];
	void push_up(int p) {
		t[p].s1=t[ls(p)].s1+t[rs(p)].s1;
//		t[p].ms1=t[ls(p)].ms1+t[rs(p)].ms1;
		
		t[p].s2=t[ls(p)].s2+t[rs(p)].s2;
//		t[p].ms2=t[ls(p)].ms2+t[rs(p)].ms2;
		
		t[p].s3=t[ls(p)].s3+t[rs(p)].s3;
		t[p].ms3=t[ls(p)].ms3+t[rs(p)].ms3;
	}
	void down(int p,tree tag,int len) {
		
		/*3*/
		t[p].mt3+=t[p].t1*t[p].t2*tag.cnt3+t[p].t1*tag.mt2+t[p].t2*tag.mt1+tag.mt3;
		t[p].cnt3+=tag.cnt3;
		
	 	t[p].ms3+=t[p].s3*tag.cnt3+t[p].s1*tag.mt2+t[p].s2*tag.mt1+tag.mt3*len;
		t[p].s3+=tag.t1*t[p].s2+tag.t2*t[p].s1+tag.t1*tag.t2*len;
		
		/*1,2*/
		t[p].mt1+=t[p].t1*tag.cnt3+tag.mt1;
		t[p].t1+=tag.t1;
//		t[p].ms1+=t[p].s1*tag.cnt1+tag.mt1*len;
		t[p].s1+=tag.t1*len;
		
		t[p].mt2+=t[p].t2*tag.cnt3+tag.mt2;
		t[p].t2+=tag.t2;
//		t[p].ms2+=t[p].s2*tag.cnt2+tag.mt2*len;
		t[p].s2+=tag.t2*len;
		
		return ;
	}
	void push_down(int p,int l,int r) {
		down(ls(p),t[p],mid-l+1);
		down(rs(p),t[p],r-mid);
		t[p].mt1=t[p].t1=t[p].cnt1=0;
		t[p].mt2=t[p].t2=t[p].cnt2=0;
		t[p].mt3=t[p].t3=t[p].cnt3=0;		
		return ;
	}
	void update1(int p,int l,int r,int nl,int nr,int k) {
		if(nl<=l&&r<=nr) {
//			if(k==0) return ;
			down(p,tree{k,0,0,0,0,0,0,0,0,0,0,0,0,0,0},r-l+1);
			return ;
		}
		push_down(p,l,r);
		if(nl<=mid) update1(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update1(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
	void update2(int p,int l,int r,int nl,int nr,int k) {
		if(nl<=l&&r<=nr) {
			down(p,tree{0,0,0,0,0,k,0,0,0,0,0,0,0,0,0},r-l+1);
			return ;
		}
		push_down(p,l,r);
		if(nl<=mid) update2(ls(p),l,mid,nl,nr,k);
		if(mid<nr) update2(rs(p),mid+1,r,nl,nr,k);
		push_up(p);
		return ;
	}
	void modify(int p,int l,int r,int nl,int nr,int k) {
		if(nl<=l&&r<=nr) {
			down(p,tree{0,0,0,0,1,0,0,0,0,1,0,0,0,0,1},r-l+1);
			return ;
		}
		push_down(p,l,r);
		if(nl<=mid) modify(ls(p),l,mid,nl,nr,k);
		if(mid<nr) modify(rs(p),mid+1,r,nl,nr,k);
//		push_up(p);
		return ;
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nl<=l&&r<=nr) {
			return t[p].ms3;
		}
		push_down(p,l,r);
		int ans=0;
		if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
		if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
//		push_up(p);
		return ans;
	}
}
struct node{
	int l,r,id;
}s[N];
bool cmp(node a,node b) {
	return a.r<b.r;
}
stack<int>sta,stb;
int a[N],ans[N],la[N],lb[N],b[N];
seg::tree tt;
signed main(){
	fil();
int T=read();
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++) b[i]=read();
	int q=read();
	for(int i=1;i<=q;i++) {
		int l=read(),r=read();
		s[i]=node{l,r,i};
	}
	sort(s+1,s+1+q,cmp);
	a[0]=1e18+5,b[0]=1e18+5;
	int cnt=1;
	sta.push(0);stb.push(0);
	for(int i=1;i<=n;i++) {
		/**/
		int las=i;
		while(!sta.empty()&&a[sta.top()]<a[i]) {
			seg::update1(1,1,n,la[sta.top()],las-1,a[i]-a[sta.top()]);
			las=la[sta.top()];
			sta.pop();
		}
		
//		if(las>1)seg::update1(1,1,n,1,las-1,0);
		sta.push(i); 
		la[i]=las;
		seg::update1(1,1,n,i,i,a[i]);
		/**/
		
		int lasb=i;
		while(!stb.empty()&&b[stb.top()]<b[i]) {
			seg::update2(1,1,n,lb[stb.top()],lasb-1,b[i]-b[stb.top()]);
			lasb=lb[stb.top()];
			stb.pop();
		}
		
//		if(lasb>1) seg::update2(1,1,n,1,lasb-1,0);
		stb.push(i); 
		lb[i]=lasb;
		seg::update2(1,1,n,i,i,b[i]);
		
		/**/
//		tt.cnt1=tt.cnt2;
//		tt.cnt3=1;
//		seg::down(1,tt,n);
//		seg::push_down(1,1,n);
		seg::modify(1,1,n,1,n,0);
//		cout<<seg::query(1,1,n,1,n)<<endl;
		while(s[cnt].r<=i&&cnt<=q) {
			ans[s[cnt].id]=seg::query(1,1,n,s[cnt].l,i);
			cnt++;
		}
	}
	for(int i=1;i<=q;i++) {
//		cout<<ans[i]<<endl;
		printf("%llu\n",ans[i]);
	}
	return 0;	
}

