#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=1105;
char s[N],t[N];
const int mod=1e9+7;
int ksm(int a,int b) {
	if(b==0) return 1;
	if(b==1) return a;
	int s=ksm(a,b/2);s=s*s%mod;
	if(b%2==1) s=s*a%mod;
	return s%mod;
}
signed main(){
	//fil();
	scanf("%s",s+1);
	int n=strlen(s+1);
	scanf("%s",t+1);
	int k=read();
	int cnt1=1,cnt2=0;
	for(int i=1;i<=k;i++) {
		int x=cnt2;
		cnt2=cnt2*(n-2)%mod+cnt1*(n-1)%mod;
		cnt2%=mod;
		cnt1=x;
		cnt1%=mod;
	}
//	cout<<cnt1<<" "<<cnt2<<endl; 
	int ans=0; 
	for(int i=1;i<=n;i++) {
		int tag=1;
		for(int j=1;j<=n;j++) {
			if(t[(i+j-1-1)%n+1]!=s[j]) {
				tag=0;break;
			}
		}
		if(tag==1) {
			if(i==1) ans+=cnt1;
			else ans+=cnt2*ksm(n-1,mod-2)%mod;
			ans%=mod;
//			if(i==1&&k==1) continue;
//			ans=(ans+ksm(n-1,k-1))%mod;
		} 
	}
	cout<<ans<<endl;
	return 0;
}

