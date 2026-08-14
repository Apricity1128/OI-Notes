#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int N=1e6+100;
int a[N];
deque<int>q;
int main(){
	int n,k;
	cin>>n>>k;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
//	int h=0,t=0;
	for(int i=1;i<=n;i++){
		while(!q.empty()&&i-q.front()+1>k) q.pop_front();
		while(!q.empty()&&a[q.back()]>a[i]) q.pop_back();
		q.push_back(i);
		if(i>=k) cout<<a[q.front()]<<" ";
	}
	q.clear();
	cout<<endl;
	for(int i=1;i<=n;i++){
		while(!q.empty()&&i-q.front()+1>k) q.pop_front();
		while(!q.empty()&&a[q.back()]<a[i]) q.pop_back();
		q.push_back(i);
		if(i>=k) cout<<a[q.front()]<<" ";
	}	
	return 0;
}
