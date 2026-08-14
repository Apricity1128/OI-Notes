#include<bits/stdc++.h>
using namespace std;
namespace IO{
    char buf[1<<20],*p1,*p2;
    #define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<20,stdin),p1==p2)?0:*p1++)
    template<typename T> inline static void read(T &x){x=0;int f=1;char ch=getchar();while(ch<'0'||ch>'9'){if(ch=='-') f=-1;ch=getchar();}while(ch>='0'&&ch<='9'){x=(x*10)+(ch^48);ch=getchar();}if(f==-1) x=-x;}
    template<typename T,typename ...Args> inline static void read(T& x,Args& ...args){read(x);read(args...);}
    template<typename T> inline static void write(char c,T x){T p=x;if(!p) putchar('0');if(p<0){putchar('-');p=-p;}int cnt[105],tot=0;while(p){cnt[++tot]=p%10;p/=10;}for(int i=tot;i>=1;i--){putchar(cnt[i]+'0');}putchar(c);}
    template<typename T,typename ...Args> inline static void write(const char c,T x,Args ...args){write(c,x);write(c,args...);}
}using namespace IO;
#define ll long long
#define endl '\n'
#define F(i,x,y) for(int i=(x);i<=(y);++i)
#define Fo(i,x,y) for(int i=(x);i>=(y);--i)
#define fin(a) freopen(#a".in","r",stdin)
#define fout(a) freopen(#a".out","w",stdout)
const int N=2e4+10,mod=1e9+7;
ll n,m;
int k,t;
int x[N],y[N];
ll ksm(ll a,ll b,ll res=1){
	while(b){
		if(b&1) res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}return res;
}
signed main(){
	fin(count);
	fout(count);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	cin>>T;
	int in2=ksm(2,mod-2);
	while(T--){
		cin>>n>>m>>k>>t;
		if(n*m<2*k-1){
			cout<<0<<endl;
			continue;
		}
		if(t==0){
			if(k==2){
				ll tmp1=(n*m-3)%mod*4%mod;
				ll tmp2=(n*m-4)%mod*(2*(n-2+m-2)%mod)%mod;
				if(n*m<=4) tmp2=0;
				ll tmp3=(n*m-5)%mod*(n-2)%mod*(m-2)%mod;
				if(n*m<=5) tmp3=0;
				cout<<((tmp1+tmp2)%mod+tmp3)%mod*in2%mod<<endl;
			}
			else{
				
			}
			continue;
		}
		for(int i=1;i<=t;++i){
			cin>>x[i]>>y[i];
		}
	}	
	return 0;
}
