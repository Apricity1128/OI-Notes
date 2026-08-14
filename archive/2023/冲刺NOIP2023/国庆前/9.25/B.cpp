#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=2e4+100;
char s[N];
bool tag1[N],tag2[N];
int dp[N][5000];
const int mod=993244353;
signed main(){
//	freopen("lycoris.in","r",stdin);
//	freopen("lycoris.out","w",stdout);
	int n;cin>>n;
	char s1[7]="sakana",s2[10]="chinanago";
	
	scanf("%s",s+1);
	
	for(int i=1;i<=n;i++) {
		for(int j=0;j<6;j++) {
			if(i-j<1) break;
			if(s1[5-j]==s[i-j]||s[i-j]=='?') {
			}else{
				tag1[i]=0;
				break;
			}
			if(j==5) tag1[i]=1;
		}
		for(int j=0;j<9;j++) {
			if(i-j<1) break;
			if(s2[8-j]==s[i-j]||s[i-j]=='?') {
			}else{
				break;
			}
			if(j==8) tag2[i]=1;
		}
	}
	int D=2000;
	dp[0][D]=1;
	for(int i=1;i<=n;i++) {
		
		for(int j=1;j<=2*D;j++) {
			if(s[i]=='?') {
				dp[i][j]=(dp[i-1][j]*26%mod+((tag1[i])?(-dp[i-6][j]+dp[i-6][j-1]+mod):0)+(tag2[i]?(dp[i-9][j+1]-dp[i-9][j])%mod:0)+mod)%mod;
			}else{
				dp[i][j]=dp[i-1][j]; // sa??na
				if(tag1[i]) dp[i][j]+=(dp[i-6][j-1]-dp[i-6][j]+mod);
				if(tag2[i]) dp[i][j]+=(dp[i-9][j+1]-dp[i-9][j]+mod);
				dp[i][j]%=mod;
			}		
		}
	}
	cout<<dp[n][D]%mod<<endl;	
	return 0;
}

