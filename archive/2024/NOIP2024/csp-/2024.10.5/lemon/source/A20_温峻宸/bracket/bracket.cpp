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
ll qpow(ll a,ll k=md-2) {ll s=1;for(;k;k>>=1,a=a*a%md)if(k&1)s=s*a%md;return s;}
using namespace std;
const int M=2e6,N=M+10;
char s[N];ll n,res;
namespace S0{
	void solve(){
		res=0;
		for(int l=1;l<=n;l++){
			int cnt1=0,cnt2=0;
			for(int r=l;r<=n;r++){
				if(s[r]=='(')cnt2++;
				else {if(cnt2)cnt2--;else cnt1++;}
				if(cnt2&&cnt1)res+=abs(cnt2-cnt1)+1;
				else res+=cnt2+cnt1;
				
			}
		}
		wr(res,'\n');
	}
}
namespace SA{
	void solve(){
		res=0;
		f(i,1,n)res+=i*(n-i+1);
		wr(res,'\n');
	}
}
namespace SB{
	void solve(){
		ll nn=n,ans=0;
		res=0;
		if(s[1]==')')nn--;
		if(s[n]=='(')nn--;
		f(i,1,nn)if(i&1)res+=(nn-i+1);else res+=(nn-i+1)/2;
		ans+=res;
		if(s[1]==')')ans+=nn+1;
		if(s[n]=='(')ans+=nn+1;
		if(s[1]==')'&&s[n]=='(')ans++;
		wr(ans,'\n');
	}
}
ll a[N];
namespace SC{
	void solve(){
		int j;
		f(i,1,n)if(s[i]=='(')j=i;
		f(i,1,n)a[i]=i*(n-i+1)+a[i-1];
		// f(i,1,n)a[i]+=a[i-1];
		ll res=0;
		f(r,1,j)res+=a[r];
		f(l,j+1,n)res+=a[n-l+1];
		res+=j*(n-j);
		wr(res,'\n');
	}
}
namespace SD{
	int b[N];
	void solve(){
		int m=0,j=0;
		f(i,1,n)if(s[i]=='(')b[++m]=i;
		res=0;
		for(int l=1;l<=n;l++){
			int cnt1=b[j]-l,cnt2=0;
			for(int k=j;k<=m;k++){
				cnt2++;
				int x=b[k+1]-b[j]-1;
				if(cnt2<=x)cnt1+=x-cnt2,cnt2=0;
				else {
					if(cnt1){
						if(cnt1>=cnt2)res+=(cnt1-cnt2)*(x+1)/2+x*(1+x)/2;
						else if(cnt1<=cnt2-x)res+=(cnt2-cnt1)*(x+1)/2-x*(1+x)/2;
						else res+=0;
					}
					else res+=(cnt2+cnt2-x)*(1+x)/2;
					cnt2-=x;
				}
			}
			// for(int r=l;r<=n;r++){
			// 	if(s[r]=='(')cnt2++;
			// 	else {if(cnt2)cnt2--;else cnt1++;}
			// 	if(cnt2&&cnt1)res+=abs(cnt2-cnt1)+1;
			// 	else res+=cnt2+cnt1;
			// }
			while(j<=m&&b[j]<=l)j++;
		}
		wr(res,'\n');
	}
}
void solve(){
	cin>>n>>(s+1);
	if(n<=5000)return S0::solve();
	int cnt1=0,cnt2=0,cnt3=0;
	f(i,1,n)cnt1+=s[i]==')',cnt2+=s[i]=='(';
	f(i,1,n-1)cnt3+=s[i]==s[i+1];
	if(!cnt1||!cnt2)return SA::solve();
	if(cnt3==0)return SB::solve();
	SC::solve();
	// if(cnt2<=10)return SD::solve();
	// f(i,1,n)cerr<<s[i]<<' ';cerr<<endl;
}
int main(){
	infile("bracket.in");
	outfile("bracket.out");
	CLOSE
	int t;cin>>t;
	while(t--)solve();
	return 0;
}