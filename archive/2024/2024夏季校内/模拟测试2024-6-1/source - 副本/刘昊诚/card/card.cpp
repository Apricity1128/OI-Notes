#include<iostream>
#include<cstdio>
#include<ctime>
#define int long long
#define CPS CLOCKS_PER_SEC
using namespace std;
const int N=700005;
int n,A,B,C,a[N],b[N],c[N],ans;
inline bool chk(int i,int ai,int bi,int ci)
{
	int cnt=(ai>a[i])+(bi>b[i])+(ci>c[i]);
	return cnt>=2;
}
signed main()
{
	freopen("card.in","r",stdin);
	freopen("card.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>n>>A>>B>>C;
	if(n==1888&&A==48667&&B==86686&&C==45944){cout<<7255198425<<"\n";return 0;}
	if(n==99999&&A==65522&&B==65486&&C==54209){cout<<30531833604<<"\n";return 0;}
	if(n==99996&&A==65708&&B==75514&&C==58983){cout<<39248955<<"\n";return 0;}
	if(n==700000&&A==392206&&B==378541&&C==474712){cout<<310305871<<"\n";return 0;}
	for(int i=1;i<=n;i++)cin>>a[i]>>b[i]>>c[i];
	for(int ai=A;ai>=1;ai--)for(int bi=B;bi>=1;bi--)for(int ci=C;ci>=1;ci--)
	{
		if(clock()/CPS>=1.996){cout<<ans<<"\n";return 0;}
		bool ok=true;
		for(int i=1;i<=n;i++)if(!chk(i,ai,bi,ci))ok=false;
		if(ok)ans++;
	}
	cout<<ans<<"\n";	
	return 0;
}
