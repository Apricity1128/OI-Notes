#include <bits/stdc++.h>
#define ll long long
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
	freopen("circle.in","r",stdin);
	freopen("circle.out","w",stdout);
}
const int N=510;
char s[N][N];
int f[N],dp[N][N][N];
int main(){
//	fil();
	int n=read();
	for(int i=1;i<=n;i++) scanf("%s",s[i]+1);
	for(int i=1;i<=n;i++) {
		f[i]=i+1;
		for(int j=i+1;j<=n;j++) {
			if(s[i][j]=='W') {
				f[i]=j+1;
				s[j][i]='E';
			} 
			if(s[i][j]=='E') {
				s[j][i]='W';
			}
		}
	}
	dp[0][0][0]=1;int sum=0;
	for(int i=2;i<=n;i++) {
		for(int j=f[i];j<=n;j++) {
			for(int k=1;k<=n;k++ ) {
				dp[i][j][k]=dp[i-1][j][k-1]+dp[i][j-1][k-1];
				sum+=dp[i][j][k];
			}
		}
	}
	cout<<sum<<endl;
	return 0;
}

