#include <bits/stdc++.h>
#define int long long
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
const int N=1e5+500;
int a[N][33],sum1[N][32],sum2[N][32];
signed main(){
	int n=read();
	for(int i=1;i<=n;i++) {
		int x=read();
		int cnt=0;
		while(x) {
			a[i][cnt++]=(x&1);
			x>>=1;
		}
	}
	int t=1,ans=0;
	for(int i=0;i<=30;i++) {
		int sum=0,sum1=0,sum2=0;
		for(int j=1;j<=n;j++) {
			sum=sum^a[j][i];
			if(sum==1) sum1++;
			else sum2++;
			if(sum==1) ans+=((sum2+1)*t);
			else ans+=(sum1*t);
		}
//		cout<<ans<<endl;
		t=t*2;
	}
	cout<<ans<<endl;
	int res=0,mi=1;
//	for(int i=0;i<=31;i++) {
//		if(i>=1) mi=mi*2;
//		for(int j=1;j<=n;j++) {
//			if(a[j][i]==1) {
//				sum+=
//			}else{
//				
//			}
//		}
//	}
	//fil();
	return 0;
}

