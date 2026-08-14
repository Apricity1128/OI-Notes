#include <bits/stdc++.h>
using namespace std;
#define ll long long
int n,m;
const int N=2e6+100;
int a[N];
deque<int>q;
int main(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) scanf("%d",&a[i]);
	for(int i=1;i<=n;i++){
		while(!q.empty()&&i-q.front()>m) q.pop_front();
		printf("%d\n",a[q.front()]);
		while(!q.empty()&&a[q.back()]>a[i]) q.pop_back();
		q.push_back(i);
	}
	return 0;
}
