#include <bits/stdc++.h>
#define int long long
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
const int N=5e5+50;
int a[N],dp[N][2],ttag[N];
int n;pii b[N];
bool check(int x) {
	int sum=1;
	for(int i=1;i<=n;i++) {
		b[i].fi=a[i];
		b[i].se=i;
		ttag[i]=-a[b[i].se];
	}
	sort(b+1,b+1+n);
	ttag[x]+=1;
	int l=x,r=x;
	for(int i=1;i<=n;i++) {
		int t=b[i].se;
		if(t<=x) {
			while(t<l) {
				l--;sum++;
				ttag[l]+=sum;
//				if(tag[t]) break;tag[t]=sum+1;
//				t++;sum++;
			}
//			sum+=(t-b[i].se);
		}else{
			while(t>r) {
				r++;sum++;
				ttag[r]+=sum;
//				t--;sum++;
			}
//			sum+=(b[i].se-t);
		}	
	}
	return true;
}
int t[N*4],tag[N*4];
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define mid (l+r>>1)
void push_up(int p){
	t[p]=max(t[ls(p)],t[rs(p)]);
}
void push_down(int p) {
	t[ls(p)]+=tag[p],t[rs(p)]+=tag[p];tag[ls(p)]+=tag[p],tag[rs(p)]+=tag[p];tag[p]=0;return;
}
void upd(int p,int l,int r,int nl,int nr,int k) {
	if(nl<=l&&r<=nr) {
		t[p]+=k;tag[p]+=k;return ;
	}
	push_down(p);
	if(nl<=mid) upd(ls(p),l,mid,nl,nr,k);
	if(mid<nr) upd(rs(p),mid+1,r,nl,nr,k);
	push_up(p);
}
int qry(int p,int l,int r,int nl,int nr) {
	if(nl<=l&&r<=nr) {
		return t[p];
	}
	push_down(p);
	int ans=-1e9;
	if(nl<=mid) ans=max(ans,qry(ls(p),l,mid,nl,nr));
	if(mid<nr) ans=max(ans,qry(rs(p),mid+1,r,nl,nr));
	return ans;
}
void work() {
	n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	int cnt=0;
	for(int i=1;i<=4*n;i++) t[i]=tag[i]=0;check(1);
	for(int i=1;i<=n;i++) upd(1,1,n,i,i,ttag[i]);
	if(qry(1,1,n,1,n)<=0) cnt++;
	for(int i=2;i<=n;i++) {
		upd(1,1,n,1,i-1,1);
		upd(1,1,n,i+1,n,-1);
		for(int j=1;j<=n;j++) {
			cout<<qry(1,1,n,j,j)<<" ";
		}
		cout<<endl;
		if(qry(1,1,n,1,n)<=0) {
			cout<<i<<endl;
			cnt++;
		}
	}
	cout<<cnt<<"\n";
//	int l=1,r=n,res1=0,res2=-1;
//	while(l<=r) {
//		int mid=(l+r)/2;
//		
//		if(check(mid)) {
//			res1=mid;
//			r=mid-1;
//		}else{
//			l=mid+1;
//		}
//	}
//	l=1,r=n;
//	while(l<=r) {
//		int mid=(l+r)/2;
//		if(check(mid)) {
//			res2=mid;
//			l=mid+1;
//		}else{
//			r=mid-1;
//		}
//	}
//	cout<<res2-res1+1<<endl;
}
signed main() {
//	fil();
	int T=read();
	while(T--) work();
	return 0;
}

