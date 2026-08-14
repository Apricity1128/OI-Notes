#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
union cs{
	int a;
	ll b;
	ll c;
}u,v;
int a[10];
int main(){
	v.a=3;
	u.b=1;
	a[2]=5;
	cout<<sizeof sizeof a;
//	cout<<v.a;
	return 0;
}

