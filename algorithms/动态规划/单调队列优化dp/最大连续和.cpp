#include <bits/stdc++.h>
using namespace std;
#define ll long long
int n,m;
const int N=2e5+100;
int a[N],s[N];
deque<int>q;
int main(){
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		s[i]=s[i-1]+a[i];
	}
	//ans=max{-1*min{s[j]}+s[i] }; j=[i-m,i-1];
	int ans=-(1e9);
	q.push_back(0);
	for(int i=1;i<=n;i++){
		while(!q.empty()&&i-q.front()>m) q.pop_front();
		ans=max(ans,s[i]-s[q.front()]);
		while(!q.empty()&&s[q.back()]>s[i]) q.pop_back();
		q.push_back(i);
	}
	cout<<ans;
	return 0;
}
