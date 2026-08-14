#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("divide.in","r",stdin);
	freopen("divide.out","w",stdout);
}
const int N=2e5+100,mod=998244353;
int dp[N][2];
struct SEG{
	int tree[N*4];
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	void push_up(int p){
		tree[p]=tree[ls(p)]+tree[rs(p)];
		tree[p]%=mod;
	}
	#define MID int mid=(l+r)>>1;
	void update(int p,int l,int r,int x,int k){
		if(l==r) {
			tree[p]+=k;		tree[p]%=mod;

			return ;
		}
		MID;
		if(x<=k) update(ls(p),l,mid,x,k);
		else update(rs(p),mid+1,r,x,k);
		push_up(p);
		return ;
	} 
	int query(int p,int l,int r,int nl,int nr){
		if(nl<=l&&r<=nr) {
			return tree[p]%mod;
		}
		MID;
		int ans=0;
		if(nl<=mid) ans+=query(ls(p),l,mid,nl,nr);
		if(mid<nr) ans+=query(rs(p),mid+1,r,nl,nr);
		return ans%mod; 
	}
}t1,t2;
signed main(){
	fil();
	int n=read(),k=read(),m=read();
	t1.update(1,0,n,1,1);
	t2.update(1,0,n,1,1);
	for(int i=1;i<=n;i++) {
		if(i-m-1>=0){
			dp[i][0]=t1.query(1,0,n,0,i-m-1);
			t1.update(1,0,n,i,dp[i][0]);
		}
		dp[i][1]=t2.query(1,0,n,0,i-1)+t1.query(1,0,n,i-m,i-1)%mod;
		t2.update(1,0,n,i,dp[i][1]);
	}
	cout<<dp[n][1];
	return 0;
}

