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
#define int ll
#define md (1000000007)
#define inf (0x3f3f3f3f)
int re(){ll x=0;bool f=0;char ch=getchar();while(ch<48||ch>57){if(ch==45)f=1;ch=getchar();}while(ch>=48&&ch<=57){x=(x<<1)+(x<<3)+(ch^48);ch=getchar();}return f?-x:x;}int nu[30];
void wr(ll x,char p=' '){register int tot=1;if(x<0)putchar('-'),x=-x;nu[1]=x%10;x=x/10;for(;x;x=x/10)nu[++tot]=x%10;for(;tot;--tot)putchar(nu[tot]+'0');putchar(p);return ;}
ll qpow(ll a,ll k=md-2) {ll s=1;for(;k;k>>=1,a=a*a%md)if(k&1)s=s*a%md;return s;}
using namespace std;
const int M=5e6,N=M+10;
ll n,m,A,a[N],b[N],c[N];
ll ans=-(1ll<<62),res;
int q[N],head,tail;
signed main(){
	infile("insert.in");
	outfile("insert.out");
	n=re();m=re();A=re();
	f(i,1,n)a[i]=re();
	q[head=tail=1]=1;b[1]=a[1];
	f(i,2,n){
		while(tail<=head&&i-q[tail]+1>m)tail++;
		while(tail<=head&&a[q[head]]<=a[i])head--;
		q[++head]=i;
		b[i]=a[q[tail]];
	}
	q[head=tail=1]=1;c[1]=a[1];
	f(i,2,n){
		while(tail<=head&&i-q[tail]+1>m-1)tail++;
		while(tail<=head&&a[q[head]]<=a[i])head--;
		q[++head]=i;
		c[i]=a[q[tail]];
	}
	f(i,1,n)cmax(c[i],A);
	n=n-m+1;
	f(i,1,n)b[i]=b[i+m-1];
	f(i,1,n+1)c[i]=c[i+m-2];
	// f(i,1,n)wr(b[i]);_
	// f(i,1,n+1)wr(c[i]);_
	f(i,1,n)b[i]+=b[i-1];
	f(i,1,n+1)c[i]+=c[i-1];
	// res+=c[1];
	// cmax(ans,res);
	// cerr<<res<<endl;

	for(int r=1;r<m;r++)cmax(ans,c[r]+b[n]-b[r-1]);
	for(int l=1,r=m;r<=n+1;l++,r++)cmax(ans,b[l-1]+b[n]-b[r-1]+c[r]-c[l-1]);//,cerr<<l<<' '<<r<<endl;
	// wr(ans);
	for(int l=n+3-m;l<=n+1;l++)cmax(ans,b[l-1]+c[n+1]-c[l-1]);
	// for(int l=2-m,r=1;l<=n+1;l++,r++){
	// 	int nl=max(l,1ll),nr=min(r,n+1ll);
	// 	// cerr<<nl<<' '<<nr<<endl;
	// 	ll res=c[nr]-c[nl-1];
	// 	if(nl>=1)res+=b[nl-1];
	// 	if(nr<=n)res+=b[n]-b[nr];
	// 	cmax(ans,res);
	// }
	
	wr(ans);
	return 0;
}