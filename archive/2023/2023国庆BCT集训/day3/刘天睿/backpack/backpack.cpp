#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("backpack.in","r",stdin);
	freopen("backpack.out","w",stdout);
}
const int N=5e5+500;
struct node{
	int l,r,val,p;
}s[N];
int R[N],dp[N];
bool cmp(node a,node b){
	return a.r<b.r;
}
struct SEG{
	int tree[N*4];
	void push_up(int p) {
		tree[p]=max(tree[p*2],tree[p*2+1]);
		return ;
	}
	void modify(int p,int l,int r,int x,int k){
		if(l==r) {
			tree[p]+=k;
			return ;
		}
		int mid=l+r>>1;
		if(x<=mid) modify(p<<1,l,mid,x,k);
		else modify(p<<1|1,mid+1,r,x,k);
		push_up(p);
		return ;
	}
	int query(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) {
			return tree[p];
		}
		int mid=l+r>>1,ans=-1;
		if(nl<=mid) ans=max(ans,query(p<<1,l,mid,nl,nr));
		if(mid<nr) ans=max(ans,query(p<<1|1,mid+1,r,nl,nr));
		return ans;
	}
}t;
signed main(){
	fil();
	int n=read(),m=read();
	for(int i=1;i<=n;i++) {
		int l=read(),r=read(),v=read();
		s[i]=((node){l,r,v});
	}
	sort(s+1,s+1+n,cmp);
	for(int i=1;i<=n;i++) {
		R[i]=s[i].r;
	}
	for(int i=1;i<=n;i++) {
		int pos=lower_bound(R+1,R+1+n,s[i].l)-R-1;
		s[i].p=pos;
	}
	int ans=-1;
	for(int i=1;i<=n;i++) {
		if(s[i].p<1) dp[i]=s[i].val;
		else dp[i]=t.query(1,1,n,1,s[i].p)+s[i].val;
		dp[i]=max(dp[i],s[i].val);
		t.modify(1,1,n,i,dp[i]);
//		for(int j=1;j<=s[i].p;j++) {
//			dp[i]=max(dp[i],dp[j]);
//		}
//		dp[i]+=s[i].val;
		ans=max(ans,dp[i]);
	}
	cout<<ans<<endl;
	return 0;
}

