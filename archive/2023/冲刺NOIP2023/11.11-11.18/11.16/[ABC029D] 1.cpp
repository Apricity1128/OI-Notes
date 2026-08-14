#include<bits/stdc++.h>
using namespace std;
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("a.in","r",stdin);
	freopen("a.out","w",stdout);
}
const int N=100;
int a[N];
int dp[10][N][N];
int cnt;
int dfs(int num,int len,int sum,bool lim,bool pre){
	if(!lim&&!pre&&dp[num][len][sum]!=-1) return dp[num][len][sum];
	if(len==cnt+1) return sum;
	int up=lim?a[len]:9;
	int ans=0;
	for(int i=0;i<=up;i++) {
		if(i==0&&pre==1&&num==0) ans+=dfs(num,len+1,sum,lim&&(i==up),pre);
		else ans+=dfs(num,len+1,sum+(i==num),lim&&(i==up),pre&&i==0);
	}
	if(!pre&&!lim) dp[num][len][sum]=ans;
	return ans;
}
int main() {
	//fil();
//	int cnt=0;
	char c=getchar();
	while(!isdigit(c)) c=getchar();
	while(isdigit(c)) {
		a[++cnt]=(c^48);
		c=getchar();
	}
	memset(dp,-1,sizeof dp);
	for(int i=0;i<10;i++)cout<<dfs(i,0,0,1,1)<<endl;
	return 0;
}

