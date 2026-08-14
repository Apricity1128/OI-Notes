#include<cstdio>
#include<iostream>
#include<cstring>
#include<algorithm>
#include<cmath>

#include<queue>
#include<stack>
#include<map>
#include<set>
#include<deque>
#include<vector>
#include<bitset>

#include<cassert>
#include<cstdlib>
#include<complex>
#include<ctime>

#define _ putchar('\n');
#define __ putchar(' ');

#define fi first
#define se second
#define mk make_pair
#define pii pair<int,int>
#define db double
#define ll long long
#define ull unsigned long long
#define DBG printf("DBG! line:%d func:%s\n",__LINE__,__FUNCTION__);
#define CLOSE ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define infile(x)  freopen(x,"r",stdin);
#define outfile(x) freopen(x,"w",stdout);

#define cmin(i,j) (i)=min((i),(j))
#define cmax(i,j) (i)=max((i),(j))
#define f(i,j,k) for(register int i=(j),K=(k);i<=(K);i++)
#define uf(i,j,k) for(register int i=(k),J=(j);i>=(J);i--)
#define mem(t,v) memset((t),v,sizeof(t))

#define md (1000000007)
#define inf (0x3f3f3f3f)
int re(){ll x=0;bool f=0;char ch=getchar();while(ch<48||ch>57){if(ch==45)f=1;ch=getchar();}while(ch>=48&&ch<=57){x=(x<<1)+(x<<3)+(ch^48);ch=getchar();}return f?-x:x;}int nu[30];
void wr(ll x,char p=' '){register int tot=1;if(x<0)putchar('-'),x=-x;nu[1]=x%10;x=x/10;for(;x;x=x/10)nu[++tot]=x%10;for(;tot;--tot)putchar(nu[tot]+'0');putchar(p);return ;}
ll qpow(ll a,ll k) {ll s=1;for(;k;k>>=1,a=a*a%md)if(k&1)s=s*a%md;return s;}
using namespace std;
const int M=5e4,N=M+10;
// bitset<>
struct seg{
	int tr[N<<2],tag[N];
	void pushdown(int p,int l,int r){
		if(!tag[p])return ;
		if(tag[p]==1){
			tag[p<<1]=tag[p<<1|1]=1;
			tr[p<<1]=tr[p<<1|1]=0;
		}
		else{
			tag[p<<1]=tag[p<<1|1]=2;
			int mid=l+r>>1;
			tr[p<<1]=mid-l+1;tr[p<<1|1]=r-mid;
		}
		tag[p]=0;
	}
	void init(int L,int R,int p=1,int l=1,int r=M){
		if(L<=l&&r<=R)return tr[p]=r-l+1,tag[p]=2,void();
		int mid=l+r>>1;
		pushdown(p,l,r);
		if(L<=mid)init(L,R,p<<1,l,mid);
		if(mid<R)init(L,R,p<<1|1,mid+1,r);
		tr[p]=tr[p<<1]+tr[p<<1|1];
	}
	void assign(int L,int R,int p=1,int l=1,int r=M){
		if(L<=l&&r<=R)return tr[p]=0,tag[p]=1,void();
		int mid=l+r>>1;
		pushdown(p,l,r);
		if(L<=mid)assign(L,R,p<<1,l,mid);
		if(mid<R)assign(L,R,p<<1|1,mid+1,r);
		tr[p]=tr[p<<1]+tr[p<<1|1];
	}
	int ask(int p,int l,int r){
		if(l==r)return l;
		int mid=l+r>>1;
		if(tr[p<<1]==1)return ask(p<<1,l,mid);
		else return ask(p<<1|1,mid+1,r);
	}
	pii query(int L,int R,int p=1,int l=1,int r=M){
		if(L<=l&&r<=R)return mk(tr[p],ask(p,l,r));
		int mid=l+r>>1;pii res=mk(0,0);
		pushdown(p,l,r);
		if(L<=mid){
			pii x=query(L,R,p<<1,l,mid);
			res.fi+=x.fi;
			if(x.fi==1)res.se=x.se;
		}
		if(mid<R){
			pii x=query(L,R,p<<1|1,mid+1,r);
			res.fi+=x.fi;
			if(x.fi==1)res.se=x.se;
		}
		return res;
	}
}T;
int b[N],is[N],a[N],ans[N];
struct node{int op,l,r,x,id;};
void solve(vector<node>v,int L,int R){
	if(L==R){for(node x:v)b[x.id]=L;return;}
	int mid=L+R>>1;
	for(node x:v)if(x.id<=mid)if(x.op==0&&x.x==0)T.assign(x.l,x.r);
	for(node x:v)if(x.id<=mid)if(x.op==0&&x.x==1){if(T.query(x.l,x.r).fi==1)is[T.query(x.l,x.r).se]=1;}
	vector<node>v1,v2;
	for(node x:v)if(x.op==1){if(is[x.x]||T.query(x.x,x.x).fi==0)v1.push_back(x);else v2.push_back(x);}
				else {if(x.id<=mid)v1.push_back(x);else v2.push_back(x);}
	solve(v2,mid+1,R);
	for(node x:v)if(x.id<=mid)if(x.op==0&&x.x==1)if(T.query(x.l,x.r).fi==1)is[T.query(x.l,x.r).se]=0;
	for(node x:v)if(x.id<=mid)if(x.op==0&&x.x==0)T.init(x.l,x.r);
	// cerr<<L<<' '<<R<<'!'<<endl;
	// for(node x:v1)cerr<<x.id<<' ';cerr<<endl;
	// for(node x:v2)cerr<<x.id<<' ';cerr<<endl<<endl;
	solve(v1,L,mid);
	
}
vector<node>v;
int n,q;
int main(){
	infile("machine.in");
	outfile("machine.out");
	n=re();q=re();
	f(i,1,q){
		int op=re(),x;
		if(op==0){
			int l=re(),r=re(),x=re();
			v.push_back({op,l,r,x,i});
		}
		else x=re(),v.push_back({op,0,0,x,i});
	}
	T.init(1,n);
	solve(v,1,q+1);
	// for(node x:v)if(x.op==1)wr(b[x.id]);_
	
	for(node x:v)if(x.op==0&&x.x==0)T.assign(x.l,x.r);
	for(node x:v)if(x.op==0&&x.x==1)if(T.query(x.l,x.r).fi==1)is[T.query(x.l,x.r).se]=1;
	// ,cerr<<T.query(x.l,x.r).se<<endl;
	f(i,1,n)if(is[i])a[i]=1;else if(T.query(i,i).fi==0)a[i]=0;else a[i]=2;
	for(node x:v)if(x.op==1){if(is[x.x])a[x.id]=1;else if(T.query(x.id,x.id).fi==0)a[x.id]=0;else a[x.id]=2;}
	// f(i,1,n)wr(is[i]);_
	// for(node x:v)if(x.op==1)wr(a[x.id]);_
	f(i,1,q)ans[i]=-1;
	for(node x:v)if(x.op==1){
		if(b[x.id]<=x.id)ans[x.id]=a[x.id];
		else ans[x.id]=2;
	}
	f(i,1,q)if(ans[i]!=-1){
		if(ans[i]==0)puts("0");
		else if(ans[i]==1)puts("1");
		else puts("?");
	}
	return 0;
}
