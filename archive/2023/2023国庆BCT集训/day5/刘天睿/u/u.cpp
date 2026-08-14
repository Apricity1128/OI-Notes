#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("u.in","r",stdin);
	freopen("u.out","w",stdout);
}
const int N=2.1e4;
int a[N];
bool pan(int a){
	int sum=0;
	while(a){
		int c=a&1;
		if(c==1) sum++;
		a=a/2;
	}
	if(sum%2==1) return 1;
	else return 0;
}
int qz[N][N],dp[N][600],d[N][600];
int sum1[N],sum2[N];
int cost(int x,int y){
	return (sum1[y]-sum1[x-1])*(sum2[y]-sum2[x-1]);
}
int main(){
//	fil();
	int n=read(),K=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
		sum1[i]=sum1[i-1],sum2[i]=sum2[i-1];
		if(pan(a[i])) sum1[i]++;
		else sum2[i]++;
	}
	memset(dp,0x3f,sizeof dp);
	dp[0][0]=0;
	int cnt=0;
	for(int j=1;j<=K;j++) {
		d[n+1][j]=n;
		for(int i=n;i>=1;i--) {
			int minn=0x3f3f3f3f,id=0;
			for(int k=d[i][j-1];k<=d[i+1][j];k++) {
				cnt++;				
				if(dp[k][j-1]+cost(k+1,i)<minn) {
					minn=dp[k][j-1]+cost(k+1,i);
					id=k;
				}
			}
			dp[i][j]=minn;
			d[i][j]=id;
		}
	}
//	cout<<cnt<<endl;
	cout<<dp[n][K]<<endl;
	return 0;
}

