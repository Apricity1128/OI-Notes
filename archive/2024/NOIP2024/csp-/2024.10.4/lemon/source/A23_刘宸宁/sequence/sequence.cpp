#include<bits/stdc++.h>
#define fo(a,i,b) for(ll i=a;i<=b;++i)
#define Fo(a,i,b) for(ll i=a;i>=b;--i)
#define INF 0x3f3f3f3f3f3f3f3f
#define inf 0x3f3f3f3f
//#pragma GCC optimize(2)
typedef long long ll;
using namespace std;
const ll N=2e6+5;
ll n,a[N],pre[N];
stack<ll> st,st1;
struct SGT{ll l,r,sum;}tree[N<<2];
#define rt tree[root]
#define ls tree[root<<1]
#define rs tree[root<<1|1]
inline void pushup(ll root){rt.sum=max(ls.sum,rs.sum);}
inline void build(ll root,ll l,ll r){rt.l=l,rt.r=r;rt.sum=-inf;if(l==r) return rt.sum=-a[l]+l-1,void();ll mid=l+r>>1;build(root<<1,l,mid),build(root<<1|1,mid+1,r);pushup(root);}
//inline void build1(ll root,ll l,ll r){rt.l=l,rt.r=r;if(l==r) return rt.sum=-a[l]-r-1,void();ll mid=l+r>>1;build(root<<1,l,mid),build(root<<1|1,mid+1,r);pushup(root);}
inline ll ask(ll root,ll x,ll y){
	ll l=rt.l,r=rt.r;if(x<=l&&y>=r) return rt.sum;
	ll mid=l+r>>1,ans=-inf;
	if(x<=mid) ans=max(ans,ask(root<<1,x,y));
	if(y>mid) ans=max(ans,ask(root<<1|1,x,y));
	return ans;
}
int main(){
//	freopen("sequence3.in","r",stdin);
//	freopen("sequence.out","w",stdout);
	scanf("%d",&n);fo(1,i,n) scanf("%d",&a[i]);
	build(1,1,n);
	fo(1,i,n){
		while(st.size()&&a[i]>a[st.top()]) st.pop();
		if(!st.empty())pre[i]=st.top();
		st.push(i);
	}
	ll maxx=-1;
	fo(1,i,n) maxx=max(maxx,a[i]-i+ask(1,pre[i]+1,i));
	reverse(a+1,a+1+n);
	while(st.size()) st.pop();
	build(1,1,n);
	fo(1,i,n){
		while(st.size()&&a[i]>a[st.top()]) st.pop();
		if(!st.empty()) pre[i]=st.top();
		else pre[i]=0;
		st.push(i);
	}
	fo(1,i,n) maxx=max(maxx,a[i]-i+ask(1,pre[i]+1,i));
	printf("%d\n",maxx);
	return 0;
}
