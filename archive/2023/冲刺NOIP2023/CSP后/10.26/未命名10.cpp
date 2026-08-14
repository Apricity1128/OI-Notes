#include <bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(c<'0'||c>'9') tag=(c=='-'?-1:1),c=getchar();
	while(c>='0'&&c<='9') h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
void fil() {
	freopen("x.in","r",stdin);
	freopen("x.out","w",stdout);
}
const int N=1e3+100;
int dp[N][N];
int r(int a,int b) {
	if(a<=1000&&b<=1000) if(dp[a][b]) return dp[a][b];
	if(a<b) {
		if(a<=1000&&b<=1000) return dp[a][b]=r(b,a);
		else return r(b,a);
	}
	if(b==1) {
		if(a<=1000) dp[a][b]=a;
		return a;
	} 
	if(a<=1000&&b<=1000) return dp[a][b]=r(a/b,b); 
	return r(a/b,b);
}
int dp2[N][N];
struct node{
	int l,r,v;
};
vector<node>mp[N];
//map<int,vector<node> >mp;
node ans[N][N];
signed main(){
	//fil();
	cout<<r(8,20); 
		
	
	
	return 0;
}

