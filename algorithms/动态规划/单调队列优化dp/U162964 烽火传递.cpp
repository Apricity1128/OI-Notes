#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int N=2e5+100;
deque<int>q;
int f[N],a[N];
int main(){
	int n,m;
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	a[++n]=0;
	q.push_front(0);
	//f[i]=min(f[j]) j=i-k,i-k+1,...i-1
	for(int i=1;i<=n;i++){
		while(!q.empty()&&i-q.front()>m) q.pop_front();
		f[i]=f[q.empty()?0:q.front()]+a[i];
		while(!q.empty()&&f[q.back()]>f[i]) q.pop_back();
		q.push_back(i);
//		cout<<f[i]<<" ";
	}
	cout<<f[n];
	return 0;
}
