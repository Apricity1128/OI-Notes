#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pii;
#define fi first
#define se second
#define mp make_pair
#define pb push_back
const int N=2e6+10,INF=0x3f3f3f3f3f3f3f3f,mod=1e9+7;
int n,a[N];
signed main(){
	freopen("sequence.in","r",stdin);
	freopen("sequence.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>n;
	for(int i=1;i<=n;i++)cin>>a[i];
	int mn=INF,mx=-INF,ans=-INF;
	for(int i=1;i<=n;i++){
		mn=min(mn,a[i]-i);
		mx=max(mx,a[i]+i);
		ans=max(ans,a[i]-i-mn-1);
		ans=max(ans,mx-a[i]-i-1);
	}
	cout<<ans<<endl;
	return 0;
}

