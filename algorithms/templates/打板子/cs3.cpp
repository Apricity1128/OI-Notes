#include <bits/stdc++.h>
#define ll long long
using namespace std;
int read(){
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
union U{
// bool flag1, flag2, flag3, flag4, flag5;
 short a[20],c[10];
	double b[3];
} u;
int main(){
	set<int> s;
for (auto x : s) cout << x << endl;
	return 0;
}

