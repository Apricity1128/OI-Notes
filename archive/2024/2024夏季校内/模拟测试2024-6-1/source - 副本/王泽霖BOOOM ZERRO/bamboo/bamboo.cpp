#include<iostream>
#include<cstdio>
#include<cstdlib>
#include<ctime>
using namespace std;
int h[105];int n;long long m;
bool ok(long long k){
	long long sum=0;
	for(int i=1; i<=n; i++)sum+=(k-h[i]%k)%k;
	return sum<m;
}
int main(){
	freopen("bamboo.in","r",stdin);
	freopen("bamboo.out","w",stdout);
	scanf("%d%lld",&n,&m);long long l,r,ans1=1;
	for(int i=1; i<=n; i++)scanf("%d",&h[i]);
	srand(19260817);
//	for(int i=10000000; i>=1; i--){
//		if(ok(i)){
//			cout<<i<<endl;
//			break;
//		}
//	}
	while(1){
		l=ans1,r=100000000000ll;
		while(r-l>1){
			long long mid=l+r>>1;
			if(ok(mid))l=mid;
			else r=mid-1;
		}long long la=ans1;
		if(ok(r))ans1=r;
		else ans1=l;
		if(la==ans1){
			break;
		}
	}int T=5000;
//	cout<<ans1; 
	while(T--){
		l=ans1,r=ans1+rand()*1ll*rand()*1ll%(100000000000ll-ans1);
		long long tr=r;
		while(1){
			l=ans1;r=tr;
			while(r-l>1){
				long long mid=l+r>>1;
				if(ok(mid))l=mid;
				else r=mid-1;
			}long long la=ans1;
			if(ok(r))ans1=r;
			else ans1=l;
			if(la==ans1){
//				ans1=la;
				break;
			}
		}
	}
	cout<<ans1;
	
	return 0;
} 
