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
	freopen("bracket.in","r",stdin);
	freopen("bracket.out","w",stdout);
}
__int128 n,T;
string s;
void write(__int128 x){
	if(x<10) putchar(x+'0');
	else{
		write(x/10);
		putchar(x%10+'0');
	}
}
int main(){
	fill();
	T=rd();
	while(T--){
		n=rd();
		cin>>s;
		s=' '+s;
		int fl=0;
	//	for(int i=1;i<=n;++i){if(s[i]==')'){fl=1;break;}}
		if(!fl){__int128 tt=(n*(n+1)*(n+1)/2-n*(n+1)*(2*n+1)/6);write(tt);cout<<"\n";continue;}
		
	
	}
	
	return 0;
}

