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
	freopen("array.in","r",stdin);
	freopen("array.out","w",stdout);
}
int n,m,k;
const int N=2e5+400;
int c0[N],c1[N];
bool check(int l,int r){
	if(r-l+1>m) return false;
	if( (abs(c0[r]-c0[l-1]-c1[r]+c1[l-1])<=k)||min(c0[r]-c0[l-1],c1[r]-c1[l-1])==0) return true;
	else return false;
}
int dp[N];
int main(){
	//fil();
	n=read(),m=read(),k=read();
	for(int i=1;i<=n;i++) {
		char c=getchar();
		while(!isdigit(c)) c=getchar();
//		cout<<c<<endl;
		c0[i]=c0[i-1]+(c=='0');
		c1[i]=c1[i-1]+(c=='1');
	}
	memset(dp,0x3f,sizeof dp);
	dp[0]=0;
	int idj=0;
	for(int i=1;i<=n;i++) {
//		cout<<i<<endl;
		for(int sta=)
		for(int j=max(0,i-m);j<i;j++) {
			
			if(check(j+1,i)) {
				if(dp[j]<=dp[i]) {
					dp[i]=dp[j];
					idj=j;
				}
			}//dp[i]=min(dp[i],dp[j]); 
		}
		for(int j=max(0,i-m);j<i;j++) {
			if(check(j+1,i)&&dp[j]==dp[i]) {
//				cout<<j<<" ";
			}
		}
//		cout<<endl;
//		cout<<i<<" "<<idj<<endl;
		dp[i]++;
	}
	cout<<dp[n];
	return 0;
}

