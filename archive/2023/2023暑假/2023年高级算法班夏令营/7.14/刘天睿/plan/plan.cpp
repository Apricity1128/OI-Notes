#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5e5+100;
int n,m;
void fil(){
	freopen("plan.in","r",stdin);
	freopen("plan.out","w",stdout);
}
struct people{
	ll a,b;
	ll c;
}p[N];
bool cmp(people u,people v){
	return u.c>v.c;
}
ll a[N],b[N];
bool check(int k){
	if(n==k&&(n-k)+k*2<=m+1) return 1;
	if((n-k)+k*2>m) return 0;
	else return 1;
}
int main(){
	fil();
	int T;
	cin>>T;
	while(T--) {
		cin>>n>>m;
		
		int k=0;
//		if(m<=2) {
//			k=1;
//			if(n==2) k=0;
//		}
//		else{
//			k=(m-3)/2+2;
//		}
		for(int i=0;i<=n;i++) {
			if(check(i)) k=i;
		}

		if(k==n-1) k=n-2;
		for(int i=1;i<=n;i++) {
			scanf("%lld%lld",&p[i].a,&p[i].b);
			p[i].c=p[i].b-p[i].a;
		}
		sort(p+1,p+1+n,cmp);
		ll ans=0;
		int i;
		if(n==1) {
			cout<<p[1].b<<endl;
			continue;
		}
		for(i=0;i<=min(k,n);i++) {
			if(p[i].b<p[i].a) {
				break;
			}
			ans+=p[i].b;
		}
		if(i==n) {
			ll ans1=ans-p[n-1].b+p[n-1].a+p[n].a;
			ll ans2=ans+p[n].b;
			ans=max(ans1,ans2);
		}else
		for(;i<=n;i++) ans+=p[i].a;
		cout<<ans<<endl;
	}	

	
	return 0;
} 
