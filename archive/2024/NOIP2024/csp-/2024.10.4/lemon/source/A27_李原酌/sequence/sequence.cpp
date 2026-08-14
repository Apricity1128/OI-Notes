#include<iostream>
#include<cstdio>
#include<queue>
#define int long long
using namespace std;
void fi(char *in="test.in",char *out="test.out"){freopen(in,"r",stdin);freopen(out,"w",stdout);ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);}

const int N=2e6+10;
int f[N],f2[N],a[N],rev_a[N];
signed main(){
	fi("sequence.in","sequence.out");
	int n;
	cin>>n;
	for(int i=1;i<=n;i++)cin>>a[i],rev_a[n-i+1]=a[i];
	deque<int>q,emt;
	for(int i=1;i<=n;i++){
		while(!q.empty()&&a[q.back()]+i-q.back()>=a[i])q.pop_back();
		q.push_back(i);
		int bst=q.front();
		f[i]=a[i]-a[bst]-i+bst-1;
//		cout<<i<<" "<<bst<<endl;
	}
	q=emt;
	for(int i=1;i<=n;i++)a[i]=rev_a[i];
	for(int i=1;i<=n;i++){
		while(!q.empty()&&a[q.back()]+i-q.back()>=a[i])q.pop_back();
		q.push_back(i);
		int bst=q.front();
		f2[i]=a[i]-a[bst]-i+bst-1;
	}
	int ans=-1e9;
	for(int i=1;i<=n;i++)ans=max(ans,max(f[i],f2[i]));
//	for(int i=1;i<=n;i++)cout<<f[i]<<" ";
	cout<<ans<<endl;
}
