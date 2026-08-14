#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int N=1e3+100;
bool t[N][N],dp[N][N];
void fil(){
	freopen("rock.in","r",stdin);
	freopen("rock.out","w",stdout);
}
int main(){
	fil();
int T=read();
while(T--) {
	int n=read(),m=read(),k=read(),p=read();
	for(int i=0;i<=n;i++) {
		for(int j=0;j<=m;j++) {
			dp[j][i]=0;
			t[j][i]=1;
		}
	}
	for(int i=1;i<=p;i++) {
		int x=read(),y=read();
		int tim=ceil((y-1)*1.0/(k*1.0));
		t[tim][x]=0;
	}
	for(int i=1;i<=n;i++) dp[0][i]=1;
	int ans=0;
	for(int i=1;i<=m;i++) {
		for(int j=1;j<=n;j++) {
			if(j==1) dp[i][j]=(dp[i-1][j+1]||dp[i-1][j])&&t[i][j];
			else if(j==n) dp[i][j]=(dp[i-1][j-1]||dp[i-1][j])&&t[i][j];
			else dp[i][j]=(dp[i-1][j-1]||dp[i-1][j+1]||dp[i-1][j])&&t[i][j];
			if(i==m) ans=ans||dp[i][j];
		}
	}
	if(ans==0) printf("No\n");
	else printf("Yes\n");
}
	
	return 0;
}

