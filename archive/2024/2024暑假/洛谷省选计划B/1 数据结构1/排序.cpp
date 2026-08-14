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
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define mid ((l+r)>>1)
const int N=1e5+500;
int t[N*4],tag[N*4],a[N],b[N];
void push_up(int p) {
	t[p]=t[ls(p)]+t[rs(p)];
}
void build(int p,int l,int r) {
	tag[p]=-1;
	if(l==r) {
		t[p]=b[l];
		return ;
	}
	build(ls(p),l,mid);build(rs(p),mid+1,r);
	push_up(p);
}
void push_down(int p,int l,int r) {
	if(tag[p]==-1) return ;
	tag[ls(p)]=tag[p],tag[rs(p)]=tag[p];
	t[ls(p)]=tag[p]*(mid-l+1),t[rs(p)]=tag[p]*(r-mid);
	tag[p]=-1;
}
void update(int p,int l,int r,int nl,int nr,int k) {
	if(nl>nr) return ;
	if(nl<=l&&r<=nr) {
		t[p]=k*(r-l+1);
		tag[p]=k;return ;
	}
	push_down(p,l,r);
	if(nl<=mid) update(ls(p),l,mid,nl,nr,k);
	if(mid<nr) update(rs(p),mid+1,r,nl,nr,k);
	push_up(p);
}
int query(int p,int l,int r,int nl,int nr) {
	if(nl<=l&&r<=nr) {
		return t[p];
	}
	push_down(p,l,r);
	int ans=0;
	if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
	if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
	return ans;
} 
int n,m;
struct node{
	int l,r,typ;
}q[N];
bool check(int pos,int x) {
//	cout<<pos<<" "<<x<<endl;
	for(int i=1;i<=n;i++) {
		if(a[i]>=x) b[i]=1;
		else b[i]=0;
	}
	build(1,1,n);	
//	cout<<"???";
	for(int i=1;i<=m;i++) {
//		cout<<i<<endl;
		int l=q[i].l,r=q[i].r,typ=q[i].typ;
		int sum=query(1,1,n,l,r),len=r-l+1;
//		cout<<l<<" "<<r<<" "<<sum<<endl;
		if(typ==0) {
			update(1,1,n,l,l+(len-sum-1),0);
			update(1,1,n,l+len-sum,r,1);
		}else{
			update(1,1,n,l,l+sum-1,1);
			update(1,1,n,l+sum,r,0);
		}
	}
	return query(1,1,n,pos,pos)==1;
}
int main(){
//	fil();
	n=read(),m=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
	}
	for(int i=1;i<=m;i++) {
		int typ=read(),l=read(),r=read();
		q[i]=(node{l,r,typ});
	}
	int q=read();
	int l=1,r=n,res=-1;
	while(l<=r) {
//		int mid=l+r>>1;
//		cout<<mid<<endl;
		if(check(q,mid)) {
			res=mid;
			l=mid+1;
		}else{
			r=mid-1;
		}
	}
	cout<<res<<endl;
	return 0;
}

