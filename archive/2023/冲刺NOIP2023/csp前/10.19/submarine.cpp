#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define debug if(DEBUG==1)
#define il inline
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil(){
	freopen("submarine3.in","r",stdin);
	freopen("submarine.out","w",stdout);
}
int r,c,m;
const int N=650;
bitset<N>s[N];
bitset<N>dp[N*10][N];
char a[N*10];
int main(){
//	fil();
	r=read(),c=read(),m=read();
	for(int i=1;i<=r;i++) {
		for(int j=1;j<=c;j++) {
			char x;
			scanf(" %c",&x);
			s[i][j-1]=(x=='.');
			dp[0][i][j-1]=(x=='.');
		}
	}
	scanf("%s",a+1);
	int ans=0;
	for(int k=1;k<=m;k++) {	
		for(int i=1;i<=r;i++) {
			if(a[k]=='S') {
				dp[k][i]=dp[k-1][i-1];
			}
			if(a[k]=='E') {
				dp[k][i]=dp[k-1][i]<<1;
			}
			if(a[k]=='N') {
				dp[k][i]=dp[k-1][i+1];
			}
			if(a[k]=='W') {
				dp[k][i]=dp[k-1][i]>>1;
			}
			if(a[k]=='?') {
				dp[k][i]=(dp[k-1][i-1]|dp[k-1][i+1]|(dp[k-1][i]<<1)|(dp[k-1][i]>>1));
			}
			dp[k][i]=dp[k][i]&s[i];
		}	
	}
	for(int i=1;i<=r;i++) {
		for(int j=0;j<c;j++) {
			if(dp[m][i][j]) ans++; 
		}
	}
	cout<<ans;
	return 0;
}

