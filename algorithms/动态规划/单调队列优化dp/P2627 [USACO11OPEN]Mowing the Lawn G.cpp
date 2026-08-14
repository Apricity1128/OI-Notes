#include <bits/stdc++.h>
using namespace std;
#define ll long long
//f[i]=min(f[j]) ,j=i-1,i-m-1...
deque<ll>q;
const int N=1e5+100;
ll a[N],f[N];
int main(){
	int n,k;
	ll ans=0;
	cin>>n>>k;
	for(int i=1;i<=n;i++) {
		cin>>a[i];
		ans+=a[i];
	}
	a[++n]=0;
	q.push_back(0);
	ll ans2=0;
	for(int i=1;i<=n;i++) {
		while(!q.empty()&&i-q.front()>k+1) q.pop_front();
		f[i]=f[q.front()]+a[i];
		while(!q.empty()&&f[q.back()]>f[i]) q.pop_back();
		q.push_back(i);	
	}
	cout<<ans-f[n]<<endl;
	return 0;
}
