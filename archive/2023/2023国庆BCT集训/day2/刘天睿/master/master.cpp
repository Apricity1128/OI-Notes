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
const int N=5e5+50;
char a[N],b[N];
int s[N],mu[N];
const int mod=998244353;
signed main(){
	fil();
	scanf("%s",a+1);
	scanf("%s",b+1);
	int n=strlen(a+1),m=strlen(b+1);
	int delta=0,delta2=0;
	if(n<m) delta=m-n;
	if(m<n) delta2=n-m;
	mu[0]=1;
	for(int i=1;i<=max(n,m);i++) mu[i]=mu[i-1]*2%mod;
	for(int i=n;i>=1;i--) {
		s[delta+i]=(s[delta+i+1]+(a[i]=='1')*mu[n-i]%mod)%mod;
	}
	for(int i=delta;i>=1;i--) s[i]=s[i+1];
	int ans=0;
	for(int i=1;i<=m;i++) {
		if(b[i]=='1') ans=(ans+s[i])%mod;
	}
	cout<<ans%mod;
	return 0;
}
