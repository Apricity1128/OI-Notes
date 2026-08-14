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
	freopen("data.in","r",stdin);
	freopen("data.out","w",stdout);
}
const int N=215;
int dp[N][N][N];char s[N][N];
int q[N*2],head=1,tail=0;
int main(){
//	fil();
	int n=read(),m=read(),x0=read(),y0=read(),k=read();
	for(int i=1;i<=n;i++) {
		scanf("%s",s[i]+1);
	}
	int ans=0;
	for(int i=0;i<=k;i++) {
		for(int j=1;j<=n;j++) {
			for(int t=1;t<=m;t++) dp[i][j][t]=-1e7;
		}
	}
	dp[0][x0][y0]=0;
	for(int i=1;i<=k;i++) {
		int l=read(),r=read(),typ=read();
		int len=r-l+1;
		if(typ==1) {
			for(int y=1;y<=m;y++) {
				head=1,tail=0;
				for(int x=n;x>=1;x--) {
					if(s[x][y]=='x') {
						head=1,tail=0;continue;
					}
					while(head<=tail&&dp[i-1][x][y]+x>=dp[i-1][q[tail]][y]+q[tail]) tail--;
					while(head<=tail&&q[head]>x+len) head++;
					q[++tail]=x;
					dp[i][x][y]=dp[i-1][q[head]][y]-x+q[head];
					ans=max(ans,dp[i][x][y]);
//					if(dp[i][x][y]>=0) {
//						cout<<"?"<<x<<" "<<y<<" "<<dp[i][x][y]<<" "<<q[head]<<endl;
//					}
				}
			}
		} else if(typ==2) {
			for(int y=1;y<=m;y++) {
				head=1,tail=0;
				for(int x=1;x<=n;x++) {
					if(s[x][y]=='x') {
						head=1,tail=0;continue;
					}
					while(head<=tail&&dp[i-1][x][y]-x>=dp[i-1][q[tail]][y]-q[tail]) tail--;
					while(head<=tail&&q[head]<x-len) head++;
					q[++tail]=x;
					dp[i][x][y]=dp[i-1][q[head]][y]-q[head]+x;
//					if(dp[i][x][y]>=0) {
//						cout<<x<<" "<<y<<" "<<dp[i][x][y]<<endl;
//					}
					ans=max(ans,dp[i][x][y]);
				}
			}
		} else if(typ==3) {
			for(int x=1;x<=n;x++) {
				head=1,tail=0;
				for(int y=m;y>=1;y--) {
					if(s[x][y]=='x') {
						head=1,tail=0;continue;
					}
					while(head<=tail&&dp[i-1][x][y]+y>=dp[i-1][x][q[tail]]+q[tail]) tail--;
					while(head<=tail&&q[head]>y+len) head++;
					q[++tail]=y;
					dp[i][x][y]=dp[i-1][x][q[head]]+q[head]-y;
					ans=max(ans,dp[i][x][y]);
				}
			}
		} else{
			for(int x=1;x<=n;x++) {
				head=1,tail=0;
				for(int y=1;y<=m;y++) {
					if(s[x][y]=='x') {
						head=1,tail=0;continue;
					}
					while(head<=tail&&dp[i-1][x][y]-y>=dp[i-1][x][q[tail]]-q[tail]) tail--;
					while(head<=tail&&q[head]<y-len) head++;
					q[++tail]=y;
					dp[i][x][y]=dp[i-1][x][q[head]]-q[head]+y;
					ans=max(ans,dp[i][x][y]);
				}
			}
		}
	}
	cout<<ans<<endl;
	return 0;
}

