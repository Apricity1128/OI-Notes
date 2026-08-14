#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=1010;
int tag1,tag2,tag3,tag4;
int n,m,a[N][N];
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
const int INF =1e9;
int dp1[N][N],dp2[N][N];
void fil() {
	freopen("paper3.in","r",stdin);
	freopen("paper3.out","w",stdout);
}
int main(){
	fil();
	int T;
	cin>>T;
	while(T--) {
		n=read(),m=read();
//		cout<<n<<" "<<m<<endl;
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=m;j++) {
				a[i][j]=read();
			}
		}
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=m;j++){
				if(i==1) dp1[i][j]=dp1[i][j-1]+a[i][j],dp2[i][j]=dp2[i][j-1]+a[i][j];
				else if(j==1) dp1[i][j]=dp1[i-1][j]+a[i][j],dp2[i][j]=dp2[i-1][j]+a[i][j];
				else{
				dp1[i][j]=min(dp1[i-1][j],dp1[i][j-1])+a[i][j];
				dp2[i][j]=max(dp2[i-1][j],dp2[i][j-1])+a[i][j];}
			}
		}
		if(dp1[n][m]<=0&&dp2[n][m]>=0&&dp2[n][m]%2==0){
			printf("YES\n");
		}else{
			printf("NO\n");
		}
	}
	return 0;
}

