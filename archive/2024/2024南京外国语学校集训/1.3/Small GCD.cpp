#include <bits/stdc++.h>
#define ll long long
const int DEBUG=1;
#define int long long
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
int prime[N],phi[N];
bool p[N];
void pre() {
	p[0]=1,p[1]=1,phi[1]=1;
	int sn=1e5,cnt=0;
	for(int i=2;i<=sn;i++) {
		if(!p[i]) {
			prime[++cnt]=i;
			phi[i]=i-1;	
		}
		for(int j=1;j<=cnt&&prime[j]*i<=sn;j++) {
			p[i*prime[j]]=1;
			phi[i*prime[j]]=phi[i]*phi[prime[j]];
			if(i%prime[j]==0) {
				phi[i*prime[j]]=prime[j]*phi[i];
				break;
			}
		}
	}
} 
int cnt[N],a[N];
void work(){
	int n=read();
	for(int i=1;i<=n;i++) a[i]=read();
	sort(a+1,a+1+n);
	memset(cnt,0,sizeof cnt); 
	int ans=0;
	for(int i=1;i<=n;i++) {
		int c=a[i],cur=0;
		for(int j=1;j*j<=a[i];j++) {
			if(a[i]%j==0) {
				cur+=cnt[j]*phi[j];
				if(j*j==a[i]) continue;
				cur+=cnt[a[i]/j]*phi[a[i]/j];
			}
		}
		ans+=cur*(n-i);
		for(int j=1;j*j<=a[i];j++) {
			if(a[i]%j==0) {
				cnt[j]++;
//				cur+=cnt[j]*phi[j];
				if(j*j==a[i]) continue;
				cnt[a[i]/j]++;
//				cur+=cnt[a[i]/j]*phi[a[i]/j];
			}
		}
//	for(int i=1;i<=10;i++) cout<<cnt[i]<<" ";
//	cout<<endl;

	}
//	for(int i=1;i<=10;i++) cout<<cnt[i]<<" ";
//	cout<<endl;
	cout<<ans<<endl; 
}
/*
\sum \sum gcd(
*/
signed main(){
	//fil();
	
	pre();
//	for(int i=1;i<=100;i++) {
//		cout<<prime[i]<<" ";
//		cout<<phi[i]<<"\n";
//	}
//	cout<<phi[8]<<endl;
	int T=read();
	while(T--) work();
	return 0;
}

