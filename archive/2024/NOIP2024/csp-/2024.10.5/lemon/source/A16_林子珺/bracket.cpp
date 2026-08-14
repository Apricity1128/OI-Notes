#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pii;
#define fi first
#define se second
#define mp make_pair
#define pb push_back
const int N=2e6+10,INF=0x3f3f3f3f3f3f3f3f,mod=1e9+7;
int n;
char s[N];
void solve(){
	cin>>n>>(s+1);
	if(count(s+1,s+1+n,')')==0){
		int ans=0;
		for(int i=1;i<=n;i++)ans=ans+(i+n)*(n-i+1)/2-i*(n-i+1)+(n-i+1);
		cout<<ans<<'\n';
	}
}
signed main(){
	freopen("bracket.in","r",stdin);
	freopen("bracket.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int t;cin>>t;
	while(t--)solve();
	return 0;
}

