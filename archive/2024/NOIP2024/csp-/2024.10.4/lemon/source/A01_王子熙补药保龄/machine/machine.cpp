#include<iostream>
#include<cstdio>
#include<cstring>
#include<cstdlib>
#include<ctime>
#include<algorithm>
#include<cmath>
#include<vector>
#include<map>
#include<queue>
#include<stack>
#include<string>
#define ll long long
#define bug cout<<"bug"<<"\n"
#define mk make_pair
#define fi first
#define se second
#define pii pair<ll,ll>
#define fo(i,a,b) for(ll i=a;i<=b;i++)
#define rfo(i,a,b) for(ll i=a;i>=b;i--)
#define ls (p<<1)
#define rs (p<<1|1)
using namespace std;
const ll maxn=1e6+100;
const ll inf=0x3f3f3f3f3f3f3f3f;
const double eps=1e-9;
const ll mod=1e9+7;
inline ll rd(){ll x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
void fill(){
	freopen("machine.in","r",stdin);
	freopen("machine.out","w",stdout);
}
struct node{
	ll l,r;
	ll sum;
}tree[maxn<<2];
ll n,q;
void pushup(ll p){tree[p].sum=tree[p<<1].sum+tree[p<<1|1].sum;}
void pushdown(ll p){if(tree[p].sum==0) tree[p<<1].sum=tree[p<<1|1].sum=0;}
void build(ll p,ll l,ll r){
	tree[p].l=l;
	tree[p].r=r;
	if(l==r){tree[p].sum=1;return ;}
	ll mid=(l+r)>>1;
	build(p<<1,l,mid);
	build(p<<1|1,mid+1,r);
	pushup(p);
}
void update(ll p,ll l,ll r){
	pushdown(p);
	if(l<=tree[p].l&&tree[p].r<=r){tree[p].sum=0;return;}
	ll mid=(tree[p].l+tree[p].r)>>1;
	if(l<=mid) update(p<<1,l,r);
	if(r>mid) update(p<<1|1,l,r);
	pushup(p);
}
ll ppos;
ll query(ll p,ll l,ll r){
	pushdown(p);
	if(l<=tree[p].l&&tree[p].r<=r){
		if(tree[p].sum!=0) ppos=p;
		return tree[p].sum;
	}
	ll mid=(tree[p].l+tree[p].r)>>1,res=0;
	if(l<=mid) res+=query(p<<1,l,r);
	if(r>mid) res+=query(p<<1|1,l,r);
	pushup(p);
	return res;
}
void qq(ll p){
	pushdown(p);
	if(tree[p].l==tree[p].r){tree[p].sum=inf;return ;}
	if(tree[p<<1].sum==1) qq(p<<1);
	else qq(p<<1|1); 
	pushup(p);
}
int main(){
	fill();
	n=rd(),q=rd();
	build(1,1,n);
	for(ll i=1;i<=q;i++){
		ll op;
		op=rd();
		if(op==0){
			ll l,r,x;
			l=rd(),r=rd(),x=rd();
			if(x==0) update(1,l,r);
			if(x==1){
				ll t=query(1,l,r);
				if(t==1) qq(ppos);
			}
		}
		else{
			ll x;
			x=rd();
			ll tt=query(1,x,x);
			if(tt>=inf) cout<<"1"<<"\n";
			if(tt==0) cout<<"0"<<"\n";
			if(tt==1) cout<<"?"<<"\n";
		}
	}
	return 0;
}

