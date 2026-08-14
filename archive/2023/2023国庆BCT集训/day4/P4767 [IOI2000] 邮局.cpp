#include <bits/stdc++.h>
using namespace std;
int read(){
	char c=getchar();int h=0;
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h;
}
void fil(){
	freopen("aminusb.in","r",stdin);
	freopen("aminusb.out","w",stdout);
}
const int N=1e4+100;
int w[N][400],dp[N][400],x[N],d[N][400],v,p;
int main(){
	//fil();
	v=read(),p=read();
	for(int i=1;i<=v;i++) x[i]=read();
	for(int l=1;l<=v;l++) {
		w[l][l]=0;
		for(int r=l+1;r<=v;r++) {
			w[l][r]=w[l][r-1]+x[r]-x[(l+r)/2];
		}
	}
	sort(x+1,x+v+1);
	memset(dp,0x3f,sizeof dp);
	dp[0][0]=0;
	for(int j=1;j<=p;j++) {
		d[v+1][j]=v;
		for(int i=v;i>=1;i--) {
			int minn=0x3f3f3f3f,id=0;
			for(int k=d[i][j-1];k<=d[i+1][j];k++) {
				if(dp[k][j-1]+w[k+1][i]<minn) {
					minn=dp[k][j-1]+w[k+1][i];
					id=k;
				}
			}
			dp[i][j]=minn;
			d[i][j]=id;
		}
	}
	cout<<dp[v][p]<<endl;
	return 0;
}

