#include<iostream>
using namespace std;
const int N=2e6+5;
int n,ans,a[N];
int s[N],t[N];
int main(){
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	ios::sync_with_stdio(0);
	cin>>n;
	for(int i=1;i<=n;i++) cin>>a[i];
	s[0]=2e9;
	for(int i=1;i<=n;i++){
		s[i]=min(s[i-1],a[i]-i);
		ans=max(ans,a[i]-i-s[i]-1);
	}
	t[n+1]=2e9;
	for(int i=n;i;i--){
		t[i]=min(t[i+1],a[i]+i);
		ans=max(ans,a[i]+i-t[i]-1);
	}
	cout<<ans<<"\n";
	return 0;
}
