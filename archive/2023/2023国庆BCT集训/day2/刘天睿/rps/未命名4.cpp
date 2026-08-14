#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("master.in","r",stdin);
	freopen("master.out","w",stdout);
}
const int N=3e5+100;
int dp[N][5],f[N][5],sum[N],a[N][5];
const int mod=998244353;
int ksm(int a,int b){
	if(b==1) return a%mod;
	int s=ksm(a,b/2)%mod;
	s=s*s%mod;
	if(b&1) s=s*a%mod;
	return s%mod;
}
signed main(){
//	fil();
	for(int i=1;i<=8;i++) cout<<i*ksm(8,mod-2)%mod<<endl;
	//623902721=3/8
	return 0;
}

