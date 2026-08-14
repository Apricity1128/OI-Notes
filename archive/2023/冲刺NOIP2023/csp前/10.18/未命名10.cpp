#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
const int N=2e6+500;
struct seg{
	int l,r;
}a[N];
bool cmp(seg a,seg b){
	if(a.r==b.r) return a.l>b.l;
	return a.r<b.r;
}
int f[N];
struct SEG{
	int tree[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define MID int mid=l+r>>1;
	void push_up(int p){
		tree[p]=max(tree[ls(p)],tree[rs(p)]);
		return ;
	}
	void modify(int p,int l,int r,int x,int k){
		if(l==r) {
			tree[p]=max(tree[p],k);
			return ;
		}
		MID;
		if(x<=mid) modify(ls(p),l,mid,x,k);
		else modify(rs(p),mid+1,r,x,k);
		push_up(p);
	}
	int query(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) {
			return tree[p];
		}
		MID;
		int ans=0;
		if(nl<=mid) ans=max(ans,query(ls(p),l,mid,nl,nr));
		if(mid<nr) ans=max(ans,query(rs(p),mid+1,r,nl,nr));
		return ans;
	}
}t;
int b[N*2];
int main(){
	//fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		int l=read(),r=read();
		if(l>r) swap(l,r);
		a[i]=seg{l,r};
		b[i]=l,b[n+i]=r;
	}
	sort(b+1,b+1+2*n);
	sort(a+1,a+1+n,cmp);
	int tot=unique(b+1,b+1+2*n)-b-1;
	for(int i=1;i<=n;i++) {
		a[i].l=lower_bound(b+1,b+1+tot,a[i].l)-b;
		a[i].r=lower_bound(b+1,b+1+tot,a[i].r)-b;
	}
	int ans=0;
	for(int i=1;i<=n;i++) {
		f[i]=t.query(1,1,tot,a[i].l,a[i].r)+1;
		t.modify(1,1,tot,a[i].l,f[i]);
		ans=max(ans,f[i]);
	}
	cout<<ans<<endl;
	return 0;
}
