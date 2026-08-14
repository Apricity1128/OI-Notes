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
const int N=2e4+500;
int w0[N],num[N],w[N],val[N],id[N],res[N];
bitset<N>bs[3300];
bitset<N>dp;
int main(){
//	fil();
	int n=read(),cnt=0;
	for(int i=1;i<=n;i++) {
		w0[i]=read();
	}
	for(int i=1;i<=n;i++) {
		num[i]=read();
		int sum=0;
		for(int j=0;sum+(1<<j)<=num[i];j++) {
			w[++cnt]=w0[i]*(1<<j);val[cnt]=(1<<j);	id[cnt]=i;
			sum+=(1<<j);
		}
		if(sum!=num[i]) {
			w[++cnt]=w0[i]*(num[i]-sum);val[cnt]=num[i]-sum;id[cnt]=i;
		}
	}
	memset(dp,0x3f,sizeof dp);
	dp[0]=0;
	int k=read();
	for(int i=1;i<=cnt;i++) {
		for(int j=k;j>=w[i];j--) {
			dp[j]
			if(j-w[i]>=0) {
				if(dp[j-w[i]]+val[i]<dp[j]) {
					bs[i][j]=1;	
				}else{
					bs[i][j]=0;	
				}
				dp[j]=min(dp[j],dp[j-w[i]]+val[i]);
			}
		}
	}
	cout<<dp[k]<<endl;int k0=k;
	for(int i=cnt;i>=1;i--) {
		if(bs[i][k]==1) {
			k-=w[i];
			res[id[i]]+=val[i];
		}
	}
	int tot=0;
	for(int i=1;i<=n;i++) {
		cout<<res[i]<<" ";
		assert(res[i]<=num[i]);
		tot+=res[i];
	}
	assert(dp[k0]==tot);
	cout<<endl;
	return 0;
}

