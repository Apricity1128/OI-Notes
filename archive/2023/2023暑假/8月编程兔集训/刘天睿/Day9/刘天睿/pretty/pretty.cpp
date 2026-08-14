#include <bits/stdc++.h>
using namespace std;
#define int long long

int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h; 
}
const int N=2010;
int n,p;
int dp[N][15][150];
void fil(){
	freopen("pretty.in","r",stdin);
	freopen("pretty.out","w",stdout);
}
inline int change(int x,int k){
	//x的第k位赋1
	return x|(1<<k);
}
signed main(){
	fil();
	n=read(),p=read();
	int m=(1<<7);
	dp[0][0][0]=1;
	for(int i=0;i<n;i++){
		if(i>=1){
			for(int j=0;j<7;j++){
				for(int S=0;S<m;S++){
					for(int k=0;k<=9;k++) {
						dp[i+1][(j*10+k)%7][change(S,(j*10+k)%7)]=(dp[i+1][(j*10+k)%7][change(S,(j*10+k)%7)]+dp[i][j][S])%p;
					}
				}
			}
		}
		else{
			for(int k=0;k<10;k++)
			dp[i+1][k%7][change(0,k%7)]=(dp[i+1][k%7][change(0,k%7)]+dp[i][0][0])%p;
		}
	}
	int ans=0;
	for(int i=0;i<=6;i++) {
		ans+=dp[n][i][m-1];
		ans%=p;
	}
	cout<<ans;
	return 0;
}
