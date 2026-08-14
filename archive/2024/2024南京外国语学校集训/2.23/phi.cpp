#include <bits/stdc++.h>
#define int long long
#define db if(0)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("zote.in","r",stdin);
//	freopen("data.out","w",stdout);
}
int calc_phi(int x) {
	if(x==1) return 0;
	int res=x;
	for(int i=2;i*i<=x;i++) {
		if(x%i!=0) continue;
		res=res/(i)*(i-1);
		while(x%i==0) x/=i;
	}
	if(x>1) res=res/x*(x-1);
	return res; 
}
const int mod=998244353;
int phi[50];
int ksm(int a,int b,int p) {
	if(b<=0) return 1;
	if(b==1) return a%p;
	int s=ksm(a,b/2,p);
	s=s*s%p;
	if(b%2==1) s=s*a%p;
	return s; 
}
#define ll int
//ll ksm(ll base, ll exp, ll mod) {
//    ll ans = 1;
//    while (exp != 0) {
//        if (exp & 1) {
//            ans = ans * base;
//            if (ans >= mod)
//                ans = ans % mod + mod;
//        }
//        base = base * base, exp >>= 1;
//        if (base >= mod)
//            base = base % mod + mod;
//    }
//    return ans;
//}
const int N=1e5+5;
int a[N];
int calc(int x,int n,int p) {
	if(a[x]==1) return 1;
	if(x==n) return a[x];
	if(phi[p]==1) return 0;
	int res=a[n],tag=0;
	for(int i=n;i>=x+2;i--) {
		int tmp=res;res=1;
		if(res>=phi[p]) {
			tag=1;break;
		}
		
		for(int j=1;j<=tmp;j++) {
			if(a[i-1]==1) break;
			if(a[i-1]==1) {
//				break;
			}
			res=res*a[i-1];
			if(res>=phi[p]) {
				tag=1;break;
			}
		}
		if(tag) break;
	}
	int t=ksm(a[x],calc(x+1,n,p+1)+tag*phi[p+1],phi[p]);
	return t;
}
int dp[N],pre[N],sum[N];
void out(int x) {
	if(x==0) return ;
	out(x/10);
	putchar(x%10+'0');
}
int mi[N];
signed main(){
	fil();
	int n=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
	} 
	int x=mod,tot=0;
	while(x) {
		phi[++tot]=x;
		x=calc_phi(x);
	}
	mi[0]=1;
	for(int i=1;i<=n;i++) {
		pre[i]=calc(i,n,1);
		mi[i]=mi[i-1]*2%mod;
	}
	//std:1184947566
    for (int i = 1; i <= n; i++)
        for (int j = 0; j <= 30 && i + j <= n; j++)  {
//        	std::cout<<i<<" "<<i+j<<" ";
//        	std::cout<<calc(i,i+j,1)<<std::endl;;
		}
//		return 0;
	for(int i=1;i<=n;i++) {
		dp[i]=dp[i-1]+ksm(2,i-2,mod)*a[i]%mod;
		sum[i]=sum[i-1]+pre[i]*mi[i-2>0?i-2:0]%mod+dp[i-1];
		sum[i]%=mod;
		dp[i]%=mod;
		for(int j=1;j<i;j++) {
			dp[i]+=dp[j-1]+calc(j,i,1)*mi[j-2>0?j-2:0]%mod;
			dp[i]%=mod;
		}
//		cout<<dp[i]<<" \n";
//		dp[i]+=sum[max((int)1,i-40)-1];dp[i]%=mod;
	}
	out(dp[n]);
	return 0;
}

