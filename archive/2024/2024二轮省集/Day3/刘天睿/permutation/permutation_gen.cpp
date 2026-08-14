#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
#define fi firest
#define se second
using namespace std;
void fil() {
//	freopen("permutation.in","r",stdin);
	freopen("permutation7.in","w",stdout);
}
//3:20
//2:1e3
//2:(r-l+1)<=10
//3:1e7
int read() {
	char c=getchar();int h=0,tag=1;
	while(!isdigit(c)) tag=(c=='-'?-1:1),c=getchar();
	while(isdigit(c)) h=(h<<1)+(h<<3)+(c^48),c=getchar();
	return h*tag;
}
mt19937 mt(time(NULL));
signed main() {
	int cnt=0;
	fil();
	int T=10;
	cout<<T<<endl;
	for(int i=1;i<=T;i++) {	
		int B=100,C=10;
		int a=mt()%C+1,b=a+10;
		if(a>b) swap(a,b);
		int c=mt()%(B-10)+1,d=c+10;
		if(c>d) swap(c,d);
//		if(a*b>c*d) swap(a,c),swap(b,d);
		cout<<a<<" "<<b<<" "<<c<<" "<<d<<endl;
	}
	return 0;
}

