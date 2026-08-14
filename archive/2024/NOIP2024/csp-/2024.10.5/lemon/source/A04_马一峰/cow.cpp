#include<bits/stdc++.h>
using namespace std;
int q,y,n;
long long x,ans,posx,posy,mod=1e9+7;
long long p[300005];
map<long long,int> mp;
int main(){
	freopen("cow.in","r",stdin);
	freopen("cow.out","w",stdout);
	scanf("%d",&q);
	while(q--){
		scanf("%lld %d",&x,&y);
		if(mp[x]==0){
			n++;
			p[n]=x;
		}
		mp[x]=y;
		ans=0,posx=0,posy=0;
		sort(p+1,p+1+n);
		for(int i=1;i<=n;i++){
			if(posy>=p[i]){
				posy=posy+mp[p[i]];
			}
			else{
				ans=ans+(posy+posx)*(posy-posx+1)/2%mod;
				posx=p[i];
				posy=p[i]+mp[p[i]]-1;
			}
		}
		ans=ans+(posy+posx)*(posy-posx+1)/2%mod;
		cout<<ans<<"\n";
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
