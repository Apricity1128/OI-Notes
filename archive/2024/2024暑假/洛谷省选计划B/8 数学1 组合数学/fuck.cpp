#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const LL MOD=998244353;
LL QuickPow(LL x,LL p)
{
	LL ans=1,base=x;
	while(p)
	{
		if(p&1)	ans=ans*base%MOD;
		base=base*base%MOD;
		p>>=1;
	}
	return ans;
}
LL S[5005][5005],n,m,k;
LL Calc(LL s,LL t)
{
	cout<<s<<" "<<t<<endl;
	LL ans=1;
	for(LL i=s;i>=s-t+1;--i) {
		cout<<"tims"<<i<<endl;
		ans=ans*i%MOD;
	}
	return ans;
}
int main(){
	scanf("%lld %lld %lld",&n,&m,&k);
	m=QuickPow(m,MOD-2);
	S[0][0]=1;
	for(LL i=1;i<=k;++i)	for(LL j=1;j<=i;++j)	S[i][j]=(S[i-1][j]*j%MOD+S[i-1][j-1])%MOD;
	LL ans=0,st=1;
	for(LL i=0;i<=k;++i) {
		cout<<Calc(n,i)<<endl;
	}	
	//ans=(ans+S[k][i]*Calc(n,i)%MOD*st%MOD)%MOD,st=st*m%MOD;
	printf("%lld",ans);
	return 0;
}

