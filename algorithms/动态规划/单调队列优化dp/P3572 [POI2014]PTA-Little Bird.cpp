#include <bits/stdc++.h>
using namespace std;
#define ll long long
//f[i]=min(f[j]+(a[j]<a[i]) ) j=i-
const int N=1e6+100;
int a[N],f[N];
deque<int>q;
int main() {
	int n,m;
	cin>>n;
	for(int i=1;i<=n;i++) scanf("%d",&a[i]);
	cin>>m;
while(m--){
	int k;
	scanf("%d",&k);
	q.clear();
	q.push_back(1);
//	a[0]=1e9;
	for(int i=2;i<=n;i++){
		while(!q.empty()&&i-q.front()>k) q.pop_front();
		f[i]=f[q.front()]+(a[q.front()]<=a[i]);
		while(!q.empty()&&(f[q.back()]>f[i]||(a[q.back()]<a[i]&&f[q.back()]==f[i]))) q.pop_back();
		q.push_back(i);
 	}
 	printf("%d\n",f[n]);
// 	cout<<f[n]<<"\n";
}
	return 0;
}
