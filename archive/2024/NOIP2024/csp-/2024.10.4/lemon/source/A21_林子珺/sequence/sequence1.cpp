#include <bits/stdc++.h>
using namespace std;
//#define int long long
typedef pair<int,int> pii;
#define fi first
#define se second
#define mp make_pair
#define pb push_back
const int N=2e6+10,INF=0x3f3f3f3f,mod=1e9+7;
int n,a[N];
struct node{
	int mx,ta;
}t[N*4];
inline void pushup(int p){t[p].mx=max(t[p<<1].mx,t[p<<1|1].mx);}
inline void pushdown(int p){
	if(!t[p].ta)return;
	t[p<<1].mx+=t[p].ta;
	t[p<<1].ta+=t[p].ta;
	t[p<<1|1].mx+=t[p].ta;
	t[p<<1|1].ta+=t[p].ta;
	t[p].ta=0;
}
void update(int p,int l,int r,int L,int R,int val){
	if(!val)return;
	if(L<=l&&r<=R){
		t[p].mx+=val;
		t[p].ta+=val;
		return;
	}
	int m=(l+r)>>1;
	pushdown(p);
	if(L<=m)update(p<<1,l,m,L,R,val);
	if(R>m)update(p<<1|1,m+1,r,L,R,val);
	pushup(p);
}
int query(int p,int l,int r,int L,int R){
	if(L<=l&&r<=R)return t[p].mx;
	int m=(l+r)>>1,ans=-INF;
	pushdown(p);
	if(L<=m)ans=max(ans,query(p<<1,l,m,L,R));
	if(R>m)ans=max(ans,query(p<<1|1,m+1,r,L,R));
	return ans;
}
void build(int p,int l,int r){
	if(l==r){
		t[p].mx=l-1;
		return;
	}
	int m=(l+r)>>1;
	build(p<<1,l,m);
	build(p<<1|1,m+1,r);
}
int stx[N],tx,stn[N],tn;
signed main(){
	freopen("sequence3.in","r",stdin);
	freopen("sequence.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++)cin>>a[i];
	build(1,1,n);
	int ans=-INF;
	for(int i=1;i<=n;i++){
		update(1,1,n,1,n,-1);
		while(tx&&a[stx[tx]]<=a[i]){
			update(1,1,n,stx[tx-1]+1,stx[tx],a[i]-a[stx[tx]]);
			tx--;
		}
		stx[++tx]=i;
		while(tn&&a[stn[tn]]>=a[i]){
			update(1,1,n,stn[tn-1]+1,stn[tn],a[stn[tn]]-a[i]);
			tn--;
		}
		stn[++tn]=i;
		ans=max(ans,query(1,1,n,1,i));
	}
	cout<<ans<<endl;
	return 0;
}
/*
3
1 10 100
*/
