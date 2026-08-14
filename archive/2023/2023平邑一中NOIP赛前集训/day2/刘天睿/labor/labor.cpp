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
	freopen("labor.in","r",stdin);
	freopen("labor.out","w",stdout);
}
const int N=1e5+100;
int n,x;
int a[N];
struct BIT{
	int tree[N];
	#define lowbit(x) (x&-x)
	void init() {
		memset(tree,0,sizeof tree);
	}
	int query(int l,int r) {
		int ans=0;
		while(r) {
			ans+=tree[r];
			r-=lowbit(r);
		}
		l--;
		while(l) {
			ans-=tree[l];
			l-=lowbit(l);
		}
		return ans;
	}
	void update(int x,int k){
		while(x<=n) {
			tree[x]+=k;
			x+=lowbit(x);
		}
	}
}t;
int rt[N];
struct SEG{
	struct tree{
		int ls,rs,val;
	}t[N*32];
	#define ls(x) (t[x].ls)
	#define rs(x) (t[x].rs)
	#define MID int mid=l+r>>1; 
	void push_up(int p) {
		t[p].val=t[ls(p)].val+t[rs(p)].val;
		return ;
	}
	int cnt;
	int modify(int pre,int l,int r,int x,int k){
		int p=++cnt;
		t[p]=t[pre],t[p].val+=k;
		if(l==r) {
			return p;
		}
		MID;
		if(x<=mid) ls(p)=modify(ls(pre),l,mid,x,k);
		else rs(p)=modify(rs(pre),mid+1,r,x,k);
		push_up(p);
		return p;
	}
	void build(){
		for(int i=1;i<=n;i++) rt[i]=modify(rt[i-1],1,n,a[i],1);
	}
	int query(int p,int q,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) {
			return t[q].val-t[p].val; 
		} 
		MID;
		int ans=0;
		if(nl<=mid) ans+=query(ls(p),ls(q),l,mid,nl,nr);
		if(mid<nr) ans+=query(rs(p),rs(q),mid+1,r,nl,nr);
		return ans;
	} 
}t2;
bool check(int mid) {
	t.init();
	int l=1,r=mid;
	int cnt=0;
	for(int i=1;i<=r;i++) {
		cnt+=t.query(a[i]+1,n);
		t.update(a[i],1);
	}
	if(cnt>=x) return 1;
	while(r+1<=n) {
		cnt-=t2.query(rt[l+1-1],rt[r],1,n,1,a[l]);
		cnt+=t2.query(rt[l+1-1],rt[r],1,n,a[r+1],n); 
		if(cnt>=x) return 1;
		l++,r++;
	}
	if(cnt>=x) return 1;
	return 0;
}
signed main(){
	fil();
	n=read(),x=read();
	for(int i=1;i<=n;i++) a[i]=read();
	t2.build();
	int l=1,r=n,mid=0,ans=0;
	while(l<=r) {
		mid=l+r>>1;
		if(check(mid)) {
			r=mid-1;
			ans=mid;
		}else{
			l=mid+1;
		}
	}
	cout<<ans<<endl;
	return 0;
}
