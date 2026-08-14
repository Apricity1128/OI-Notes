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
	freopen("school.in","r",stdin);
	freopen("school.out","w",stdout);
}
int n,m,s;
const int N=5050;
int dp[N][N];
int main(){
	//fil();
	n=read(),m=read(),s=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=n;i++){
		for(int j=0;j<=(1<<);j++) {
			dp[i][j]
		}
	}
	return 0;
}

