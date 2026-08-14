#include<iostream>
#include<cstdio>
#define ll unsigned long long
using namespace std;
const int N=1e6+5;
ll n,x[N],cnt[1100];
int check(int a,int b){
	if(a&b)return 1;
	else return 0;
}
int main(){
	freopen("training.in","r",stdin);
	freopen("training.out","w",stdout);
	scanf("%lld",&n);
	for(int i=1;i<=n;i++){
		scanf("%lld",&x[i]);
		ll a=x[i],b=0;
		while(a){
			if((b&(1<<(a%10)))==0)b+=1<<(a%10);
			a=a/(1ll*10);
		}
		cnt[b]++;
//		cout<<b<<" "<<cnt[b]<<endl;
	} 
	ll ans=0;
	for(int i=1;i<=1023;i++){
		if(cnt[i]==0)continue;
		ans+=(cnt[i]-1)*cnt[i]/2;
		for(int j=i+1;j<=1023;j++){
			if(cnt[i]&&cnt[j]&&check(i,j)){
				ans+=cnt[i]*cnt[j];
//				cout<<i<<" "<<cnt[i]<<" "<<j<<" "<<cnt[j]<<" "<<ans<<endl;
			}
		}
	}
	cout<<ans<<endl;
	return 0;
}
