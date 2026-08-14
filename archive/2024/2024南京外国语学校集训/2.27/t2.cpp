#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
using namespace std;
inline int read(){
	int x;
	cin>>x;
	return x;
}
void fil(){
	freopen("joining.in","r",stdin);
	freopen("joining.out","w",stdout);
}
#define pii pair<int,string>
#define fi first
#define se second
bool cmp(pii a,pii b) {
	return a.se+b.se<b.se+a.se; 
}
const int mod=998244353;
int ksm(int a,int b) {
	if(b==1) return a;
	int s=ksm(a,b/2);
	s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s;
}
const int N=5e4+5;
int siz[N];
namespace seg{
	int tree[N*4];	
	#define ls(x) (x<<1)
	#define rs(x) (x<<1|1)
	#define mid (l+r>>1)
	inline void push_up(int p) {
		tree[p]=tree[ls(p)]*tree[rs(p)]%mod;
	}
	void update(int p,int l,int r,int x,int k) {
		if(l==r) {
			tree[p]+=k;
			tree[p]%=mod;
			return ;
		}
		if(x<=mid) update(ls(p),l,mid,x,k);
		else update(rs(p),mid+1,r,x,k);
		push_up(p);
	}
	void build(int p,int l,int r) {
		if(l==r) {
			tree[p]=siz[l]%mod;
			return ;
		}
		build(ls(p),l,mid);
		build(rs(p),mid+1,r);
		push_up(p);
	}
	int query(int p,int l,int r,int nl,int nr) {
		if(nr<nl) return 1;
		if(nl<=l&&r<=nr) {
			return tree[p]%mod;
		}
		int ans=1;
		if(nl<=mid) ans=ans*query(ls(p),l,mid,nl,nr)%mod;
		if(mid<nr) ans=ans*query(rs(p),mid+1,r,nl,nr)%mod;
		return ans;
	}
}
using namespace seg;
vector<pii>s;
signed main(){
	std::ios::sync_with_stdio(false);
std::ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	fil();
	int n=read(),frac=1;
	for(int i=1;i<=n;i++) {
		int m=read();
		siz[i]=m;
		for(int j=1;j<=m;j++) {
			string str;cin>>str;
			s.push_back(pii(i,str));
		}
		frac=frac*m%mod;
	}
	random_shuffle(s.begin(),s.end());
	sort(s.begin(),s.end(),cmp);
	build(1,1,n);
	int ans=0; 
	for(int i=0;i<s.size();i++) {
		int sum=0;
		int x=s[i].fi;
		string y=s[i].se;
		for(int k=0;k<y.size();k++) sum=(sum*10%mod+(y[k]-'0'))%mod;
		ans=ans+(query(1,1,n,1,x-1)*query(1,1,n,x+1,n)%mod)*sum%mod;
		ans%=mod;
		update(1,1,n,x,(ksm(10,y.size())%mod-1+mod)%mod);
		// 对所有 < rnk  
	}
	cout<<ans*ksm(frac,mod-2)%mod<<endl;
	return 0;
}
