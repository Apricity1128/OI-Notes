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
ll re(){ll x=0;bool f=0;char ch=getchar();while(ch<48||ch>57){if(ch==45)f=1;ch=getchar();}while(ch>=48&&ch<=57){x=(x<<1)+(x<<3)+(ch^48);ch=getchar();}return f?-x:x;}int nu[30];
void wr(ll x,char p=' '){register int tot=1;if(x<0)putchar('-'),x=-x;nu[1]=x%10;x=x/10;for(;x;x=x/10)nu[++tot]=x%10;for(;tot;--tot)putchar(nu[tot]+'0');putchar(p);return ;}
ll qpow(ll a,ll k) {ll s=1;for(;k;k>>=1,a=a*a%md)if(k&1)s=s*a%md;return s;}
using namespace std;
const int M=3e6,N=M+10;
ll n,a[N],ans,b[N],c[N];
int main(){
	infile("sequence.in");
	outfile("sequence.out");
	n=re();
	f(i,1,n)a[i]=re();
	f(i,1,n)b[i]=a[i]-i;
	c[n]=b[n];uf(i,1,n-1)c[i]=max(c[i+1],b[i]);
	f(i,1,n)cmax(ans,c[i]-a[i]+i-1);
	f(i,1,n)b[i]=i+a[i];
	c[n]=b[n];uf(i,1,n-1)c[i]=min(c[i+1],b[i]);
	f(i,1,n)cmax(ans,a[i]-c[i]+i-1);
	wr(ans);
	return 0;
}