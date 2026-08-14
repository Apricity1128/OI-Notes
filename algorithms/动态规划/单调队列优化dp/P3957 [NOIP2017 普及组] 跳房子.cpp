#include <bits/stdc++.h>
using namespace std;
#define ll long long
int n,d,k;
const int N=5e5+100;
ll f[N],a[N];
//f[i]=max{f[j]}+a[i] //j=i-min(1,d-g)...i-(d+g)
bool check(int g){
	deque<int>q;
	q.push_back(1);
	for(int i=2;i<=n;i++) {
		while(!q.empty()&&i-q.front())
	}
}
int main(){

	return 0;
}
