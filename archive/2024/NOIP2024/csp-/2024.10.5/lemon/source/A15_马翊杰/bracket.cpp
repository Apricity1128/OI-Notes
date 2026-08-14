#include<bits/stdc++.h>
using namespace std;
#define ll long long
int n,t;
string s;
ll ans;
int main(){
	freopen("bracket.in","r",stdin);
	freopen("bracket.out","w",stdout);
	scanf("%d",&t);
	while(t--){
		ans=0;
		scanf("%d",&n);
		cin>>s;
		ll len=s.size();
		ll t=1;
		for(int i=1;i<len;++i){
			if(s[i]!=s[i-1]) t=0;
		}
	//	cout<<t<<endl;
		if(t){
			ll p=1;
			for(ll i=1;i<=len;++i){
				ans=ans+p;
				p+=i+1;
			}
			printf("%lld\n",ans);
		}
	}
	return 0;
}
