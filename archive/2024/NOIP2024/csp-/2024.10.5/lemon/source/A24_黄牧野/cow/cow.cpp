#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
#include<map>
using namespace std;
const int N=3e5+10,MOD=1e9+7;
map<long long,long long> mp;
long long q,x,y,ans,sum[N];
long long a[N],b[N],cnt,cnt1;
int main(){
	freopen("cow.in","r",stdin);
	freopen("cow.out","w",stdout);
	scanf("%lld",&q);
	while(q--){
		cnt1=0;
		memset(b,0,sizeof(b));
		memset(sum,0,sizeof(sum));
		ans=0;
		scanf("%lld%lld",&x,&y);
		mp[x]=y;
		a[++cnt]=x;
		sort(a+1,a+cnt+1);
		for(int i=1;i<=cnt;i++){
			if(i==1||a[i]!=a[i-1]){
				b[++cnt1]=a[i];
			}
		}
		for(int i=1;i<=cnt1;i++){
			sum[i]+=mp[b[i]];
			if(sum[i]<b[i+1]-b[i]||i==cnt1){
				ans=(ans+(b[i]+b[i]+sum[i]-1)*sum[i]/2)%MOD;
			}
			else{
				sum[i+1]+=sum[i]-(b[i+1]-b[i]);
				ans=(ans+(b[i]+b[i+1]-1)*(b[i+1]-b[i])/2)%MOD;
			}
		}
		printf("%lld\n",ans%MOD);
	} 
	fclose(stdin);
	fclose(stdout);
	return 0;
}
